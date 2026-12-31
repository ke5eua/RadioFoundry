// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#include "config.h"
#if CONFIG_POCSAG
#include "ui_nav.h"
#include "ui_svc.h"
#include "pocsag/pocsag_rx.h"
#include "fmt.h"
#include "i18n.h"
#include <string.h>

static pocsag_view_t view;
static pocsag_message_t preview, selected;
static uint16_t baud = 1200;
static uint32_t filter = POCSAG_CAPCODE_ALL;
static uint32_t last_refresh;
#if CONFIG_CHANNEL_EDIT
static char capcode[8];
#endif

enum { RATE, FILTER, STATUS, DIAG, FIXED };
static void start(void)
{
	int32_t v = ui_svc_setting_get(UI_SET_PAGER_BAUD);
	baud = v == 0 || v == 512 || v == 2400 ? (uint16_t)v : 1200;
	v = ui_svc_setting_get(UI_SET_PAGER_CAPCODE);
	filter = v < 0 ? POCSAG_CAPCODE_ALL : (uint32_t)v;
	pocsag_rx_request(true, baud, filter);
}
static void stop(void) { pocsag_rx_request(false, baud, filter); }

static uint16_t count(void)
{
	pocsag_rx_view(&view);
	return FIXED + view.count;
}

static const char *body(void)
{
	return view.active ? TR(POCSAG_LISTEN, "Experimental pager RX") : TR(POCSAG_WAIT, "Use a receive-only FM channel");
}

static void item(uint16_t row, ui_item_t *it)
{
	sbuf_t b;
	sb_init(&b, it->value, sizeof it->value);
	switch (row) {
	case RATE:
		str_copy(it->label, sizeof it->label, TR(POCSAG_RATE, "Baud rate"));
		if (baud == 0) {
			sb_str(&b, TR(VALUE_AUTO, "Auto"));
			if (view.detected) { sb_chr(&b, ' '); sb_u32(&b, view.detected, 1); }
		} else sb_u32(&b, baud, 1);
		break;
	case FILTER:
		str_copy(it->label, sizeof it->label, TR(POCSAG_FILTER, "Capcode"));
		if (filter == POCSAG_CAPCODE_ALL) sb_str(&b, TR(POCSAG_ALL, "All"));
		else sb_u32(&b, filter, 1);
#if !CONFIG_CHANNEL_EDIT
		it->flags |= UI_ITEM_DIM;
#endif
		break;
	case STATUS:
		str_copy(it->label, sizeof it->label, TR(POCSAG_TOTAL, "Received pages"));
		sb_u32(&b, view.total, 1);
		it->flags |= UI_ITEM_DIM;
		break;
	case DIAG:
		str_copy(it->label, sizeof it->label, TR(POCSAG_DIAGNOSTICS, "Diagnostics"));
		break;
	default:
		if (pocsag_rx_message((uint8_t)(row - FIXED), &preview)) {
			sbuf_t label;
			sb_init(&label, it->label, sizeof it->label);
			sb_u32(&label, preview.capcode, 1);
			sb_str(&b, preview.text);
		}
		break;
	}
}

#if CONFIG_CHANNEL_EDIT
static void filter_kept(void)
{
	uint32_t v = 0;
	for (const char *p = capcode; *p; p++) {
		if (*p < '0' || *p > '9') return;
		v = 10u * v + (uint32_t)(*p - '0');
	}
	if (v > 2097151u) return;
	(void)ui_svc_setting_set(UI_SET_PAGER_CAPCODE, capcode[0] ? (int32_t)v : -1);
	start();
}
#endif

static void select(uint16_t row, bool hold)
{
	(void)hold;
	if (row == RATE) {
		(void)ui_svc_setting_set(UI_SET_PAGER_BAUD, baud == 512 ? 1200 : baud == 1200 ? 2400 : baud == 2400 ? 0 : 512);
		start();
	}
#if CONFIG_CHANNEL_EDIT
	else if (row == FILTER) {
		sbuf_t b;
		sb_init(&b, capcode, sizeof capcode);
		if (filter != POCSAG_CAPCODE_ALL) sb_u32(&b, filter, 1);
		ui_menus_text(capcode, 7, filter_kept);
	}
#endif
	else if (row == DIAG) ui_push(SCR_POCSAG_DIAG, 0);
	else if (row >= FIXED && pocsag_rx_open_message((uint8_t)(row - FIXED), &selected))
		ui_push(SCR_POCSAG_MESSAGE, 0);
}

const ui_scr_def_t ui_pocsag_screen = {
	.name = "pocsag", .flags = SF_LIST | SF_FIELD,
	.prefix = TRN(POCSAG_TITLE, "POCSAG RX"), .hint = TRN(HINT_SELECT_BACK, "Select  Back"),
	.body = body, .count = count, .item = item, .select = select, .enter = start, .leave = stop,
};

enum { D_CAPTURE, D_RSSI, D_RATE, D_SAMPLES, D_PEAK, D_PREAMBLE, D_SYNC, D_BEST, D_FUZZY, D_LOCK, D_BAUD,
	D_POLARITY, D_GOOD, D_BAD, D_GAPS, D_FAILS, D_PAGES, D_COUNT };

static uint16_t diag_count(void)
{
	pocsag_rx_view(&view);
	return D_COUNT;
}

static void diag_item(uint16_t row, ui_item_t *it)
{
	static const tr_id_t labels[] = {
		TRN(POCSAG_DIAG_CAPTURE, "Capture"), TRN(POCSAG_DIAG_RSSI, "RSSI dBm"),
		TRN(POCSAG_DIAG_RATE, "Sample rate"), TRN(POCSAG_DIAG_SAMPLES, "Samples"),
		TRN(POCSAG_DIAG_PEAK, "PCM peak"), TRN(POCSAG_DIAG_PREAMBLE, "Preamble hits"),
		TRN(POCSAG_DIAG_SYNC, "Sync words"), TRN(POCSAG_DIAG_BEST, "Best sync errors"),
		TRN(POCSAG_DIAG_FUZZY, "Near syncs"), TRN(POCSAG_DIAG_LOCK, "Sync lock"),
		TRN(POCSAG_DIAG_BAUD, "RX baud"), TRN(POCSAG_DIAG_POLARITY, "Polarity"),
		TRN(POCSAG_DIAG_GOOD, "Valid words"), TRN(POCSAG_DIAG_BAD, "Bad words"),
		TRN(POCSAG_DIAG_GAPS, "Sample gaps"), TRN(POCSAG_DIAG_FAILS, "Start failures"),
		TRN(POCSAG_TOTAL, "Received pages"),
	};
	if (row >= D_COUNT) return;
	str_copy(it->label, sizeof it->label, tr(labels[row]));
	sbuf_t b;
	sb_init(&b, it->value, sizeof it->value);
	uint32_t n = 0;
	switch (row) {
	case D_CAPTURE:
		sb_str(&b, view.active && view.raw ? "Raw active" : view.active ? TR(POCSAG_DIAG_ACTIVE, "Active") :
			!view.eligible ? TR(POCSAG_DIAG_BLOCKED, "Blocked") :
			!view.supported ? TR(POCSAG_DIAG_UNSUPPORTED, "Unavailable") : TR(POCSAG_DIAG_WAIT, "Waiting"));
		return;
	case D_RSSI: sb_i32(&b, view.rssi_dbm); return;
	case D_LOCK: sb_str(&b, view.synced ? TR(POCSAG_DIAG_LOCKED, "Locked") : TR(POCSAG_DIAG_SEARCH, "Searching")); return;
	case D_POLARITY:
		sb_str(&b, !view.polarity_known ? "-" : view.inverted ? TR(POCSAG_DIAG_INVERTED, "Inverted") : TR(POCSAG_DIAG_NORMAL, "Normal"));
		return;
	case D_RATE: n = view.rate; break;
	case D_SAMPLES: n = view.samples; break;
	case D_PEAK: n = view.peak; break;
	case D_PREAMBLE: n = view.preambles; break;
	case D_SYNC: n = view.syncs; break;
	case D_BEST: if (view.best_sync > 32) { sb_chr(&b, '-'); return; } n = view.best_sync; break;
	case D_FUZZY: n = view.fuzzy_syncs; break;
	case D_BAUD: n = view.detected; break;
	case D_GOOD: n = view.valid; break;
	case D_BAD: n = view.invalid; break;
	case D_GAPS: n = view.gaps; break;
	case D_FAILS: n = view.start_failures; break;
	case D_PAGES: n = view.total; break;
	}
	sb_u32(&b, n, 1);
}

const ui_scr_def_t ui_pocsag_diag_screen = {
	.name = "pocsag-diagnostics", .flags = SF_LIST | SF_FIELD,
	.prefix = TRN(POCSAG_DIAGNOSTICS, "Diagnostics"), .hint = TRN(HINT_BACK, "Back"),
	.count = diag_count, .item = diag_item,
};

#define COLS 16
static uint16_t detail_count(void)
{
	return 2 + (strlen(selected.text) + COLS - 1) / COLS;
}

static void detail_item(uint16_t row, ui_item_t *it)
{
	sbuf_t b;
	sb_init(&b, it->value, sizeof it->value);
	if (row == 0) {
		str_copy(it->label, sizeof it->label, TR(POCSAG_FILTER, "Capcode"));
		sb_u32(&b, selected.capcode, 1);
	} else if (row == 1) {
		str_copy(it->label, sizeof it->label, TR(POCSAG_FUNCTION, "Function"));
		sb_u32(&b, selected.function, 1);
		if (selected.truncated) sb_chr(&b, '+');
	} else {
		size_t at = (row - 2u) * COLS;
		size_t n = strlen(selected.text);
		if (at < n) {
			n -= at;
			if (n > COLS) n = COLS;
			memcpy(it->label, selected.text + at, n);
			it->label[n] = 0;
		}
	}
}

const ui_scr_def_t ui_pocsag_message_screen = {
	.name = "pocsag-message", .flags = SF_LIST | SF_FIELD,
	.prefix = TRN(POCSAG_PAGE, "Pager message"), .hint = TRN(HINT_BACK, "Back"),
	.count = detail_count, .item = detail_item,
};

uint8_t ui_pocsag_unread(void)
{
	static pocsag_view_t snap;
	pocsag_rx_view(&snap);
	return snap.unread;
}

void ui_pocsag_tick(uint32_t now)
{
	static uint32_t total;
	static pocsag_view_t snap;
	pocsag_rx_view(&snap);
	if (snap.total != total) {
		total = snap.total;
		if (ui_svc_setting_get(UI_SET_MESSAGE_TONE)) ui_svc_beep(UI_BEEP_MESSAGE);
		ui_dirty();
	}

	if ((ui_frame()->scr == SCR_POCSAG || ui_frame()->scr == SCR_POCSAG_DIAG) && now - last_refresh >= 500u) {
		last_refresh = now;
		ui_dirty();
	}
}
#endif
