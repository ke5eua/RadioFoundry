// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Tools > Repeaters (docs/spec/repeater-list.md 4, docs/user/07-channels-zones-vfo.md): the repeater list, a file of
// its own in the data flash that is not part of the programming. The list opens on the repeaters near the radio's
// position (the GPS, or the fixed position), nearest first; Search finds a call sign by its start or a name by a part
// of it. A repeater's screen tries it (the radio core tunes the VFO to it for now: radio_req_try) and adds it to the
// channels, in the zone in use, in the mode picked.
#include "config.h"
#if CONFIG_REPEATER_LIST	// the whole file
#include <string.h>
#include "ui_nav.h"
#include "ui_app.h"
#include "fmt.h"
#include "ui_svc.h"
#include "board.h"
#include "codeplug/codeplug.h"
#include "codeplug/codeplug_modes.h"
#include "codeplug/codeplug_tag.h"
#include "codeplug/rpt_list.h"
#include "aprs/aprs_fmt.h"	// aprs_distance_m, aprs_bearing_deg
#if CONFIG_M17
#include "m17/m17_frame.h"	// M17_DEST_ALL
#endif

#define RPT_HITS	24	// rows a list shows
#define RPT_ENOUGH	8	// the nearby list widens its radius until it has this many
#define NEEDLE_MAX	12

static const uint16_t radius_km[] = { 25, 50, 100, 300, 1000 };

static struct {
	rpt_hit_t hits[RPT_HITS];
	uint8_t hit_n;
	char needle[NEEDLE_MAX + 1];	// a search's text; "" = the nearby list
	rpt_service_t service;
	uint8_t filter;			// RPT_* bit of the mode shown, 0 = every mode
	uint16_t km;			// the nearby list's radius
	bool have_pos;
	int32_t lat_e7, lon_e7;
	// The repeater on view (SCR_RPT_INFO) and the mode picked for it
	rpt_t cur;
	uint8_t mode;
} rp;

// --- The modes: the list's bits, the radio's modes, their names ---
static const struct { uint8_t bit, mode; const char *name; } modes[] = {
	{ RPT_FM, RADIO_MODE_FM, "FM" },
#if CONFIG_DSTAR
	{ RPT_DSTAR, RADIO_MODE_DSTAR, "D-STAR" },
#endif
#if CONFIG_DMR
	{ RPT_DMR, RADIO_MODE_DMR, "DMR" },
#endif
#if CONFIG_P25
	{ RPT_P25, RADIO_MODE_P25, "P25" },
#endif
#if CONFIG_NXDN
	{ RPT_NXDN, RADIO_MODE_NXDN, "NXDN" },
#endif
#if CONFIG_YSF
	{ RPT_YSF, RADIO_MODE_YSF, "YSF" },
#endif
#if CONFIG_M17
	{ RPT_M17, RADIO_MODE_M17, "M17" },
#endif
};
#define MODE_N	(sizeof modes / sizeof modes[0])

// The modes of this build, as list bits
static uint8_t radio_modes(void)
{
	uint8_t m = 0;
	for (unsigned i = 0; i < MODE_N; i++)
		m |= modes[i].bit;
	return m;
}

static const char *mode_name(uint8_t bit)
{
	for (unsigned i = 0; i < MODE_N; i++) {
		if (modes[i].bit == bit)
			return modes[i].name;
	}
	return "";
}

// The modes of a repeater, as names ("FM DMR"), those this radio has
static void mode_names(sbuf_t *b, uint8_t bits)
{
	bool first = true;
	for (unsigned i = 0; i < MODE_N; i++) {
		if (bits & modes[i].bit) {
			if (!first)
				sb_chr(b, ' ');
			sb_str(b, modes[i].name);
			first = false;
		}
	}
}

// A call sign as the screens show it: one space before a D-STAR module ("Q1ABC B"), not the padding
static void call_show(sbuf_t *b, const char *call)
{
	bool gap = false;
	for (; *call != '\0'; call++) {
		if (*call == ' ') {
			gap = true;
			continue;
		}
		if (gap)
			sb_chr(b, ' ');
		gap = false;
		sb_chr(b, *call);
	}
}

// A mode's short name for a row: DV for D-STAR, and "+" after the first of several
static void mode_tag(sbuf_t *b, uint8_t bits)
{
	for (unsigned i = 0; i < MODE_N; i++) {
		if (bits & modes[i].bit) {
			sb_str(b, modes[i].bit == RPT_DSTAR ? "DV" : modes[i].name);
			if (bits & (uint8_t)~(modes[i].bit | (uint8_t)(modes[i].bit - 1u)))
				sb_chr(b, '+');
			return;
		}
	}
}

// --- Finding ---
static void refresh(void)
{
	ui_position_t p;
	rp.hit_n = 0;
	rp.have_pos = ui_svc_position(&p) && p.fix;
	if (rp.have_pos) {
		rp.lat_e7 = p.lat_e7;
		rp.lon_e7 = p.lon_e7;
	}
	uint8_t mask = rp.filter != 0 ? rp.filter : radio_modes();
	if (rp.needle[0] != '\0') {
		rp.hit_n = (uint8_t)rpt_list_find(rp.needle, mask, rp.service, rp.have_pos, rp.lat_e7, rp.lon_e7, rp.hits, RPT_HITS);
		return;
	}
	if (!rp.have_pos)
		return;
	for (unsigned i = 0; i < sizeof radius_km / sizeof radius_km[0]; i++) {
		rp.km = radius_km[i];
		rp.hit_n = (uint8_t)rpt_list_near(rp.lat_e7, rp.lon_e7, rp.km, mask, rp.service, rp.hits, RPT_HITS);
		if (rp.hit_n >= RPT_ENOUGH)
			break;
	}
}

static void search_kept(void)
{
	refresh();
	ui_frame()->focus = 0;
	ui_dirty();
}

// --- The list: Search, the mode shown, End try while trying, then the repeaters ---
enum { R_SEARCH, R_MODE, R_FIXED };

static bool trying(void)
{
	return ui_view()->trying;
}

static uint16_t fixed_rows(void)
{
	return (uint16_t)(R_FIXED + (trying() ? 1u : 0u));
}

static uint16_t list_count(void)
{
	return (uint16_t)(fixed_rows() + rp.hit_n);
}

static void hit_item(const rpt_hit_t *h, ui_item_t *it)
{
	rpt_t r;
	sbuf_t b;
	if (!rpt_list_get(h->index, &r))
		return;
	sb_init(&b, it->label, sizeof it->label);
	if (r.call[0] != '\0')
		call_show(&b, r.call);
	else
		sb_str(&b, r.name);
	sb_chr(&b, ' ');
	mode_tag(&b, r.modes & radio_modes());
	sb_init(&b, it->value, sizeof it->value);
	if (h->m != UINT32_MAX)
		sb_range_units(&b, h->m, h->bearing, ui_svc_setting_get(UI_SET_US_UNITS) != 0);
	else
		sb_freq(&b, r.rx_hz);
	if (r.off_air)
		it->flags |= UI_ITEM_DIM;
}

static void list_item(uint16_t i, ui_item_t *it)
{
	sbuf_t b;
	sb_init(&b, it->value, sizeof it->value);
	if (i == R_SEARCH) {
		str_copy(it->label, sizeof it->label, TR(RPT_ROW_SEARCH, "Search call or name"));
		sb_str(&b, rp.needle);
		return;
	}
	if (i == R_MODE) {
		str_copy(it->label, sizeof it->label, TR(RPT_ROW_MODES, "Modes"));
		sb_str(&b, rp.filter != 0 ? mode_name(rp.filter) : TR(RPT_VALUE_ALL, "All"));
		return;
	}
	if (trying() && i == R_FIXED) {
		str_copy(it->label, sizeof it->label, TR(RPT_ROW_END_TRY, "End try"));
		sb_str(&b, ui_view()->ch.name);
		return;
	}
	i = (uint16_t)(i - fixed_rows());
	if (i < rp.hit_n)
		hit_item(&rp.hits[i], it);
}

// The next mode the filter shows: every mode, then each mode of this build
static void filter_step(void)
{
	if (rp.service == RPT_SERVICE_GMRS) {
		rp.filter = rp.filter == 0 ? RPT_FM : 0;
		return;
	}
	unsigned at = 0;
	if (rp.filter != 0) {
		while (at < MODE_N && modes[at].bit != rp.filter)
			at++;
		at++;
	}
	rp.filter = at < MODE_N ? modes[at].bit : 0;
}

static void list_select(uint16_t i, bool hold)
{
	(void)hold;
	if (i == R_SEARCH) {
		ui_menus_text(rp.needle, NEEDLE_MAX, search_kept);
		return;
	}
	if (i == R_MODE) {
		filter_step();
		refresh();
		ui_dirty();
		return;
	}
	if (trying() && i == R_FIXED) {
		radio_req_try_end();
		ui_toast(TR(RPT_TOAST_TRY_ENDED, "Back where you were"));
		return;
	}
	i = (uint16_t)(i - fixed_rows());
	if (i < rp.hit_n)
		ui_push(SCR_RPT_INFO, rp.hits[i].index);
}

// Back clears a search first: the nearby list again
static bool list_key(const input_event_t *ev)
{
	if (ev->action == ACT_BACK && ev->gesture == GESTURE_PRESS && rp.needle[0] != '\0') {
		rp.needle[0] = '\0';
		refresh();
		ui_frame()->focus = 0;
		ui_dirty();
		return true;
	}
	return false;
}

static const char *list_title(void)
{
	return rp.service == RPT_SERVICE_GMRS ?
		TR(RPT_TITLE_GMRS, "GMRS repeaters") : TR(RPT_TITLE_HAM, "HAM repeaters");
}

static const char *list_body(void)
{
	static char text[64];
	sbuf_t b;
	if (rpt_list_count() == 0)
		return TR(RPT_BODY_NO_LIST, "No repeater list. Load one with the CPS.");
	if (rp.needle[0] != '\0')
		return rp.hit_n == 0 ? TR(RPT_BODY_NONE_FOUND, "No call sign or name has that text.") : NULL;
	if (!rp.have_pos)
		return TR(RPT_BODY_NO_FIX, "No position yet: search by call or name.");
	sb_init(&b, text, sizeof text);
	sb_str(&b, rp.hit_n == 0 ? TR(RPT_BODY_NONE_WITHIN, "None within ") :
		TR(RPT_BODY_WITHIN, "Nearest first, within "));
	sb_distance_short(&b, (uint32_t)rp.km * 1000u, ui_svc_setting_get(UI_SET_US_UNITS) != 0);
	return text;
}

static void list_enter(void)
{
	rpt_service_t service = ui_frame()->arg == RPT_SERVICE_GMRS ? RPT_SERVICE_GMRS : RPT_SERVICE_HAM;
	if (service != rp.service) {
		rp.needle[0] = '\0';
		rp.filter = 0;
		rp.service = service;
	}
	(void)rpt_list_init();		// the list may have been written since
	refresh();
}

const ui_scr_def_t ui_rpt_list_screen = {
	.name = "repeaters", .flags = SF_LIST | SF_FIELD, .prefix = TR_NONE,
	.hint = TRN(RPT_HINT_LIST, "OK open  Back"),
	.count = list_count, .item = list_item, .select = list_select, .key = list_key, .title = list_title,
	.body = list_body, .enter = list_enter,
};

// --- One repeater: Try, Add to channels, the mode, then what the list says about it ---
enum { I_TRY, I_ADD, I_MODE, I_OUT, I_IN, I_CODE, I_WHERE, I_NAME, I_POS, I_COUNT };

// The modes of the repeater on view that this radio has
static uint8_t cur_modes(void)
{
	return rp.cur.modes & radio_modes();
}

static uint8_t radio_mode_of(uint8_t bit)
{
	for (unsigned i = 0; i < MODE_N; i++) {
		if (modes[i].bit == bit)
			return modes[i].mode;
	}
	return RADIO_MODE_FM;
}

static void dstar_calls(char rpt1[9], char rpt2[9]);

static uint16_t info_count(void)
{
	return I_COUNT;
}

static void info_item(uint16_t i, ui_item_t *it)
{
	const rpt_t *r = &rp.cur;
	sbuf_t b;
	sb_init(&b, it->value, sizeof it->value);
	if (i >= I_OUT)
		it->flags |= UI_ITEM_INFO;
	switch (i) {
	case I_TRY:
		str_copy(it->label, sizeof it->label, TR(RPT_ROW_TRY, "Try"));
		sb_str(&b, mode_name(rp.mode));
		if (rp.mode == 0)
			it->flags |= UI_ITEM_DIM;
		break;
	case I_ADD:
		str_copy(it->label, sizeof it->label, TR(RPT_ROW_ADD, "Add to channels"));
		if (rp.mode == 0)
			it->flags |= UI_ITEM_DIM;
		break;
	case I_MODE:
		str_copy(it->label, sizeof it->label, TR(RPT_ROW_MODE, "Mode"));
		mode_names(&b, cur_modes());
		if (r->modes & ~radio_modes() & 0x7Fu) {
			sb_str(&b, " +");	// modes this radio hasn't
		}
		break;
	case I_OUT:
		str_copy(it->label, sizeof it->label, TR(RPT_ROW_OUTPUT, "Output"));
		sb_freq(&b, r->rx_hz);
		break;
	case I_IN:
		str_copy(it->label, sizeof it->label, TR(RPT_ROW_INPUT, "Input"));
		if (r->tx_hz != 0)
			sb_split(&b, r->rx_hz, r->tx_hz);
		else
			sb_str(&b, "?");
		break;
	case I_CODE:
		if (rp.mode == RPT_DMR || rp.mode == RPT_M17) {
			str_copy(it->label, sizeof it->label, rp.mode == RPT_DMR ? TR(RPT_ROW_COLOR_CODE, "Color code") : "CAN");
			if (r->cc >= 0)
				sb_u32(&b, (uint32_t)r->cc, 1);
		} else if (rp.mode == RPT_P25) {
			str_copy(it->label, sizeof it->label, "NAC");
			if (r->nac != 0)
				sb_hex(&b, r->nac, 3);
		} else if (rp.mode == RPT_DSTAR) {
			char r1[9], r2[9];
			str_copy(it->label, sizeof it->label, TR(RPT_ROW_GATEWAY, "Gateway"));
			dstar_calls(r1, r2);
			call_show(&b, r2);
		} else {
			str_copy(it->label, sizeof it->label, TR(RPT_ROW_TONE, "Tone"));
			if (r->tone.type != TONE_NONE) {
				sb_tone(&b, &r->tone);
				if (r->tsql)
					sb_str(&b, " TSQL");
			}
		}
		break;
	case I_WHERE: {
		str_copy(it->label, sizeof it->label, TR(RPT_ROW_DISTANCE, "Distance"));
		ui_position_t p;
		if (ui_svc_position(&p) && p.fix)
			sb_range_units(&b, aprs_distance_m(p.lat_e7, p.lon_e7, r->lat_e7, r->lon_e7),
				 aprs_bearing_deg(p.lat_e7, p.lon_e7, r->lat_e7, r->lon_e7), ui_svc_setting_get(UI_SET_US_UNITS) != 0);
		break;
	}
	case I_NAME:
		str_copy(it->label, sizeof it->label, r->name);
		break;
	default:
		str_copy(it->label, sizeof it->label, r->off_air ? TR(RPT_VALUE_OFF_AIR, "Listed as off the air") :
			r->exact ? TR(RPT_VALUE_EXACT, "Position: the site") : TR(RPT_VALUE_APPROX, "Position: the town"));
		break;
	}
}

// The repeater on view as a channel in the mode picked: what Try tunes and Add stores
static void as_channel(channel_t *ch)
{
	const rpt_t *r = &rp.cur;
	memset(ch, 0, sizeof *ch);
	str_copy(ch->name, sizeof ch->name, r->call[0] != '\0' ? r->call : r->name);
	ch->rx_hz = r->rx_hz;
	ch->tx_hz = r->tx_hz != 0 ? r->tx_hz : r->rx_hz;
	ch->mode = radio_mode_of(rp.mode);
	ch->bw = rp.mode == RPT_FM ? RADIO_BW_25K : RADIO_BW_12K5;
	ch->power = CODEPLUG_POWER_DEFAULT;
	ch->system = CODEPLUG_SYSTEM_NONE;
	if (rp.mode == RPT_FM) {
		ch->tx_tone = r->tone;
		if (r->tsql)
			ch->rx_tone = r->tone;
	}
	ch->color_code = r->cc >= 0 ? (uint8_t)r->cc : 1u;
	ch->timeslot = r->timeslot;
	// Unlisted input or off-air repeaters may be monitored but never keyed.
	ch->rx_only = r->tx_hz == 0 || r->off_air || !board_in_band(r->tx_hz, true);
	if (rp.mode == RPT_DSTAR && (strlen(r->call) != 8 || r->call[7] == ' '))
		ch->rx_only = true;
}

// D-STAR: the repeater with its module, and its gateway (the call with G in the module's place)
static void dstar_calls(char rpt1[9], char rpt2[9])
{
	memset(rpt1, ' ', 8);
	memcpy(rpt1, rp.cur.call, strlen(rp.cur.call));
	memcpy(rpt2, rpt1, 8);
	rpt2[7] = 'G';
	rpt1[8] = rpt2[8] = '\0';
}

static const char *why_not(const channel_t *ch)
{
	const radio_view_t *v = ui_view();
	if (rp.mode == 0)
		return TR(RPT_WHY_NO_MODE, "This radio has none of its modes");
	if (!board_in_band(ch->rx_hz, false))
		return TR(CHAN_WHY_RX_OUTSIDE_BANDS, "RX is outside the radio's bands");
	if (v->state == RS_TX || v->hotspot)
		return TR(RPT_WHY_BUSY, "Not while transmitting");
	if (v->scan != 0)
		return TR(RPT_WHY_SCAN, "Stop scanning first");
	return NULL;
}

static void try_it(void)
{
	radio_try_t t;
	memset(&t, 0, sizeof t);
	as_channel(&t.ch);
	const char *why = why_not(&t.ch);
	if (why != NULL) {
		ui_toast(why);
		return;
	}
	if (!board_in_band(t.ch.tx_hz, true))
		t.ch.rx_only = true;	// heard, not keyed: the radio can't transmit there
	if (rp.mode == RPT_DSTAR) {
		char r1[9], r2[9];
		dstar_calls(r1, r2);
		memcpy(t.rpt1, r1, 8);
		memcpy(t.rpt2, r2, 8);
	}
	t.talk = 9;
	t.nac = rp.cur.nac;
	t.rx_code = rp.cur.rx_code;
	t.tx_code = rp.mode == RPT_YSF && rp.cur.modes != RPT_YSF ? 0 : rp.cur.tx_code;
	t.can = rp.cur.cc >= 0 ? (uint8_t)rp.cur.cc : 0;
	t.rate9600 = rp.cur.rate9600;
	t.ysf_vw = rp.cur.ysf_vw;
	if (!radio_req_try(&t)) {
		ui_toast(TR(TOAST_CANT_SAVE_NOW, "Couldn't save now: try again"));
		return;
	}
	ui_go_home();
	ui_toast(TR(RPT_TOAST_TRYING, "Selecting; knob or End try returns"));
}

static bool write_channel(uint16_t num, channel_t *ch)
{
#if CONFIG_P25 || CONFIG_NXDN || CONFIG_YSF || CONFIG_DSTAR
	ui_air_conv_t air;
	memset(&air, 0, sizeof air);
#endif
	switch (rp.mode) {
#if CONFIG_DMR
	case RPT_DMR:
		ch->contact = codeplug_contact_find_index(9, true, NULL);	// talkgroup 9 when it is a contact
		break;
#endif
#if CONFIG_P25
	case RPT_P25:
		air.p25.rx_nac = rp.cur.nac != 0 ? rp.cur.nac : P25_NAC_ANY;
		air.p25.tx_nac = rp.cur.nac && rp.cur.nac < P25_NAC_ANY ? rp.cur.nac : P25_NAC_DEFAULT;
		return ui_svc_write_channel_air(num, ch, 0, &air);
#endif
#if CONFIG_NXDN
	case RPT_NXDN:
		air.nxdn.rx_ran = rp.cur.rx_code;
		air.nxdn.tx_ran = rp.cur.tx_code;
		air.nxdn.rate9600 = rp.cur.rate9600;
		return ui_svc_write_channel_air(num, ch, 0, &air);
#endif
#if CONFIG_YSF
	case RPT_YSF:
		air.ysf.rx_dgid = rp.cur.rx_code;
		air.ysf.tx_dgid = rp.cur.modes == RPT_YSF ? rp.cur.tx_code : 0;
		air.ysf.tx_vw = rp.cur.ysf_vw;
		return ui_svc_write_channel_air(num, ch, 0, &air);
#endif
#if CONFIG_M17 && (CONFIG_P25 || CONFIG_NXDN || CONFIG_YSF || CONFIG_DSTAR)
	case RPT_M17:
		air.m17.can = rp.cur.cc >= 0 ? (uint8_t)rp.cur.cc : 0;
		strcpy(air.m17.dest, M17_DEST_ALL);
		return ui_svc_write_channel_air(num, ch, 0, &air);
#endif
#if CONFIG_DSTAR
	case RPT_DSTAR: {
		char r1[9], r2[9];
		dstar_calls(r1, r2);
		memcpy(air.dstar.ur, DSTAR_CP_UR_CQ, DSTAR_CALL_LEN);
		dstar_field_set(air.dstar.rpt1, DSTAR_CALL_LEN, r1);
		dstar_field_set(air.dstar.rpt2, DSTAR_CALL_LEN, r2);
		air.dstar.flags = DSTAR_CP_VIA_RPT;
		return ui_svc_write_channel_air(num, ch, 0, &air);
	}
#endif
	default:
		break;
	}
	return ui_svc_write_channel(num, ch, 0);
}

static void add_it(void)
{
	static char msg[CODEPLUG_NAME_LEN + 32];
	channel_t ch;
	as_channel(&ch);
	const char *why = rp.mode == 0 ? TR(RPT_WHY_NO_MODE, "This radio has none of its modes") :
		!board_in_band(ch.rx_hz, false) ? TR(CHAN_WHY_RX_OUTSIDE_BANDS, "RX is outside the radio's bands") : NULL;
	if (why != NULL) {
		ui_toast(why);
		return;
	}
	if (!board_in_band(ch.tx_hz, true))
		ch.rx_only = true;
	// The name says the mode when the repeater has more than one: "Q1AAA DMR"
	if ((cur_modes() & (uint8_t)(cur_modes() - 1u)) != 0) {
		sbuf_t nb;
		char name[CODEPLUG_NAME_LEN + 1];
		str_copy(name, sizeof name, ch.name);
		sb_init(&nb, ch.name, sizeof ch.name);
		sb_str(&nb, name);
		sb_chr(&nb, ' ');
		sb_str(&nb, mode_name(rp.mode));
	}
	uint16_t num = codeplug_free_channel();
	if (num == 0) {
		ui_toast(TR(TOAST_NO_FREE_CHANNEL, "No free channel"));
		return;
	}
	if (!write_channel(num, &ch)) {
		ui_toast(TR(TOAST_CANT_SAVE_NOW, "Couldn't save now: try again"));
		return;
	}
	sbuf_t b;
	sb_init(&b, msg, sizeof msg);
	sb_str(&b, TR(RPT_TOAST_SAVED_AS, "Saved as channel "));
	sb_u32(&b, num, 1);
#if CONFIG_ZONE_EDIT
	// At the end of the zone in use (the zone editor moves it from there)
	const radio_view_t *v = ui_view();
	if (codeplug_zone_count() > 0) {
		zone_op_t op;
		memset(&op, 0, sizeof op);
		op.kind = ZONE_OP_INSERT;
		op.zone = v->zone_index;
		op.pos = v->zone_size;
		op.channel = num;
		if (ui_svc_zone_edit(&op)) {
			sb_str(&b, TR(RPT_TOAST_IN_ZONE, " in "));
			sb_str(&b, v->zone_name);
		}
	}
#endif
	ui_toast(msg);
}

static void info_select(uint16_t i, bool hold)
{
	(void)hold;
	if (i == I_TRY) {
		try_it();
	} else if (i == I_ADD) {
		add_it();
	} else if (i == I_MODE) {
		// The next mode of this repeater that the radio has
		uint8_t m = cur_modes();
		for (unsigned k = 0; k < 8u && m != 0; k++) {
			uint8_t next = (uint8_t)(rp.mode << 1);
			rp.mode = next == 0 ? 1u : next;
			if (m & rp.mode)
				break;
		}
		ui_dirty();
	}
}

static const char *info_title(void)
{
	static char t[RPT_LIST_CALL + 1];
	sbuf_t b;
	if (rp.cur.call[0] == '\0')
		return rp.cur.name;
	sb_init(&b, t, sizeof t);
	call_show(&b, rp.cur.call);
	return t;
}

static void info_enter(void)
{
	if (!rpt_list_init() || !rpt_list_get(ui_frame()->arg, &rp.cur))
		memset(&rp.cur, 0, sizeof rp.cur);
	// The mode shown in the list, else the first of the repeater's this radio has
	uint8_t m = cur_modes();
	rp.mode = (rp.filter & m) != 0 ? rp.filter : (uint8_t)(m & (uint8_t)(0u - m));
}

const ui_scr_def_t ui_rpt_info_screen = {
	.name = "repeater", .flags = SF_LIST | SF_FIELD, .prefix = TR_NONE,
	.hint = TRN(RPT_HINT_INFO, "OK pick  Back"),
	.count = info_count, .item = info_item, .select = info_select, .title = info_title, .enter = info_enter,
};

void ui_rpt_reset(void)
{
	memset(&rp, 0, sizeof rp);
}
#endif
