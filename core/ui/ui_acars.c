// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA) (changes)
#include "config.h"
#if CONFIG_ACARS
#include "ui_nav.h"
#include "ui_svc.h"
#include "acars/acars_rx.h"
#include "fmt.h"
#include "i18n.h"
#include <string.h>

// A message is copied once on selection so incoming frames cannot move it
// while the user scrolls. Keep the large copy off the small UI task stack.
static acars_view_t view;
static acars_message_t preview, selected;
static uint32_t last_refresh;

enum { RX_FREQ, VALID, PEAK, SAMPLES, GAPS, FIXED };

static uint16_t count(void)
{
	acars_rx_view(&view);
	return FIXED + view.count;
}

static const char *body(void)
{
	acars_rx_view(&view);
	return view.active ? TR(ACARS_RX_CAPTURING, "AM RX only - capturing") :
		TR(ACARS_RX_WAITING, "Select an ACARS frequency");
}

static void item(uint16_t row, ui_item_t *it)
{
	sbuf_t b;
	sb_init(&b, it->value, sizeof it->value);
	switch (row) {
	case RX_FREQ:
		str_copy(it->label, sizeof it->label, TR(ACARS_RX_FREQUENCY, "Frequency"));
		if (view.active) sb_freq(&b, view.hz);
		else sb_str(&b, TR(ACARS_RX_SELECT, "Select"));
		break;
	case VALID:
		str_copy(it->label, sizeof it->label, TR(ACARS_RX_VALID, "CRC-valid messages"));
		sb_u32(&b, view.valid, 1); break;
	case PEAK:
		str_copy(it->label, sizeof it->label, TR(ACARS_RX_LEVEL, "Audio peak"));
		sb_u32(&b, view.peak, 1); break;
	case SAMPLES:
		str_copy(it->label, sizeof it->label, TR(ACARS_RX_SAMPLES, "PCM samples"));
		sb_u32(&b, view.samples, 1); break;
	case GAPS:
		str_copy(it->label, sizeof it->label, TR(ACARS_RX_GAPS, "Capture gaps"));
		sb_u32(&b, view.gaps, 1); break;
	default:
		if (acars_rx_message((uint8_t)(row - FIXED), &preview)) {
			str_copy(it->label, sizeof it->label, preview.registration);
			sb_str(&b, preview.label);
			if (preview.flight[0]) { sb_chr(&b, ' '); sb_str(&b, preview.flight); }
		}
		break;
	}
	if (row > RX_FREQ && row < FIXED) it->flags |= UI_ITEM_DIM;
}

static void select(uint16_t row, bool hold)
{
	(void)hold;
	if (row == RX_FREQ) ui_push(SCR_ACARS_FREQ, 0);
	else if (row >= FIXED && acars_rx_message((uint8_t)(row - FIXED), &selected))
		ui_push(SCR_ACARS_MESSAGE, 0);
}

const ui_scr_def_t ui_acars_screen = {
	.name = "acars", .flags = SF_LIST | SF_FIELD,
	.prefix = TRN(ACARS_TITLE, "ACARS RX"), .hint = TRN(HINT_SELECT_BACK, "Select  Back"),
	.body = body, .count = count, .item = item, .select = select,
};

static uint16_t freq_count(void) { return acars_frequency_count; }
static void freq_item(uint16_t row, ui_item_t *it)
{
	if (row >= acars_frequency_count) return;
	sbuf_t b;
	sb_init(&b, it->label, sizeof it->label);
	sb_freq(&b, acars_frequencies[row]);
	str_copy(it->value, sizeof it->value, TR(ACARS_RX_ONLY, "AM RX"));
}
static void freq_select(uint16_t row, bool hold)
{
	(void)hold;
	if (row >= acars_frequency_count || ui_view()->state == RS_TX) return;
	// A user-selected preset ends any active scan. Ordinary VFO tuning
	// automatically selects AM in the air band and refuses PTT there.
	if (ui_view()->scan) (void)ui_svc_scan(false);
	radio_req_vfo_set(acars_frequencies[row]);
	ui_pop();
}
const ui_scr_def_t ui_acars_freq_screen = {
	.name = "acars-frequencies", .flags = SF_LIST | SF_FIELD,
	.prefix = TRN(ACARS_FREQ_TITLE, "ACARS frequencies"), .hint = TRN(HINT_SELECT_BACK, "Select  Back"),
	.count = freq_count, .item = freq_item, .select = freq_select,
};

#define TEXT_COLUMNS 22u
#define DETAIL_FIELDS 5u
static uint16_t detail_count(void)
{
	size_t n = strlen(selected.text);
	return (uint16_t)(DETAIL_FIELDS + (n + TEXT_COLUMNS - 1u) / TEXT_COLUMNS);
}
static void detail_item(uint16_t row, ui_item_t *it)
{
	sbuf_t b;
	sb_init(&b, it->value, sizeof it->value);
	switch (row) {
	case 0:
		str_copy(it->label, sizeof it->label, TR(ACARS_REG, "Aircraft"));
		sb_str(&b, selected.registration); break;
	case 1:
		str_copy(it->label, sizeof it->label, TR(ACARS_FLIGHT, "Flight"));
		sb_str(&b, selected.flight[0] ? selected.flight : "--"); break;
	case 2:
		str_copy(it->label, sizeof it->label, TR(ACARS_LABEL, "Label"));
		sb_str(&b, selected.label); break;
	case 3:
		str_copy(it->label, sizeof it->label, TR(ACARS_RX_FREQUENCY, "Frequency"));
		sb_freq(&b, selected.hz); break;
	case 4:
		str_copy(it->label, sizeof it->label, TR(ACARS_MSG_AGE, "Received ago"));
		sb_age_long(&b, ui_st.now_ms - selected.heard_ms); break;
	default: {
		size_t at = (row - DETAIL_FIELDS) * TEXT_COLUMNS;
		size_t n = strlen(selected.text);
		if (at < n) {
			if (n - at > TEXT_COLUMNS) n = at + TEXT_COLUMNS;
			memcpy(it->label, selected.text + at, n - at);
			it->label[n - at] = 0;
		}
		break;
	}
	}
}

const ui_scr_def_t ui_acars_message_screen = {
	.name = "acars-message", .flags = SF_LIST | SF_FIELD,
	.prefix = TRN(ACARS_MESSAGE_TITLE, "ACARS message"), .hint = TRN(HINT_BACK, "Back"),
	.count = detail_count, .item = detail_item,
};

void ui_acars_tick(uint32_t now)
{
	if (ui_frame()->scr == SCR_ACARS && now - last_refresh >= 500u) {
		last_refresh = now;
		ui_dirty();
	}
}
#endif
