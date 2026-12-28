// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#include "config.h"
#if CONFIG_MDC1200
#include "ui_nav.h"
#include "ui_svc.h"
#include "mdc/mdc_rx.h"
#include "fmt.h"
#include "i18n.h"

static uint32_t last_refresh;
static uint16_t count(void) { return 1u + mdc_rx_count(); }

static void item(uint16_t row, ui_item_t *it)
{
	sbuf_t b;
	sb_init(&b, it->value, sizeof it->value);
	if (row == 0) {
		str_copy(it->label, sizeof it->label, TR(SET_MDC_RX, "MDC-1200 decode"));
		sb_str(&b, ui_svc_setting_get(UI_SET_MDC_RX) ?
			TR(VALUE_ON, "On") : TR(VALUE_OFF, "Off"));
		return;
	}
	mdc_heard_t heard;
	if (!mdc_rx_heard((uint8_t)(row - 1), &heard)) return;
	sbuf_t label;
	sb_init(&label, it->label, sizeof it->label);
	sb_str(&label, "ID ");
	sb_hex(&label, heard.message.id, 4);
	if (heard.message.op == 1) {
		sb_str(&b, heard.message.arg == 0x80 ? TR(MDC_BEGIN, "Beginning") :
			heard.message.arg == 0 ? TR(MDC_END, "End") : "PTT");
	} else {
		sb_str(&b, "Op ");
		sb_hex(&b, heard.message.op, 2);
		sb_chr(&b, '/');
		sb_hex(&b, heard.message.arg, 2);
	}
}
static void select(uint16_t row, bool hold)
{
	(void)hold;
	if (!row) (void)ui_svc_setting_set(UI_SET_MDC_RX, !ui_svc_setting_get(UI_SET_MDC_RX));
}
static const char *body(void)
{
	return mdc_rx_active() ? TR(MDC_LISTEN, "Listening on FM") :
		TR(MDC_WAIT, "Enable decode on an FM channel");
}
const ui_scr_def_t ui_mdc_screen = {
	.name = "mdc", .flags = SF_LIST | SF_FIELD,
	.prefix = TRN(MDC_TITLE, "MDC-1200 IDs"), .hint = TRN(HINT_SELECT_BACK, "Select  Back"),
	.count = count, .item = item, .body = body, .select = select,
};

void ui_mdc_tick(uint32_t now_ms)
{
	if (ui_frame()->scr == SCR_MDC && now_ms - last_refresh >= 500u) {
		last_refresh = now_ms;
		ui_dirty();
	}
}
#endif
