// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr.
// Typed settings interface: actual menu descriptors and ordinary setter path.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "config.h"
#include "ui/ui.h"
#include "ui/ui_svc.h"
#include "sim/ui_sim.h"
#include "storage/storage.h"
#include "settings/settings.h"
#include "debuglink/dl_frame.h"

static bool tx, busy;
static storage_region_t region = STORAGE_REGION_OURS;
bool radio_transmitting(void) { return tx; }
bool storage_job_busy(void) { return busy; }
storage_region_t storage_region(void) { return region; }
void settings_get_stats(settings_stats_t *st) { memset(st, 0, sizeof *st); }

static void put32(uint8_t *p, uint32_t v)
{
	for (unsigned k = 0; k < 4; k++)
		p[k] = (uint8_t)(v >> (8u * k));
}

int main(void)
{
	static uint8_t out[1024];
	uint8_t r[10] = {0};
	sim_reset(sim_geom_find("240x320"), SIM_MAP_K);
	size_t n = ui_cps_settings_execute(r, 1, out, sizeof out);
	assert(out[0] == DL_ST_OK && out[1] == 1 && n > 20);
	uint8_t ids[256];
	memcpy(ids, out + 2, n - 2);
	for (size_t i = 0; i < n - 2; i++) {
		assert(ids[i] != UI_SET_PRIVACY_KEY && ids[i] != UI_SET_PRIVACY_TYPE);
		r[0] = 1; r[1] = ids[i];
		size_t k = ui_cps_settings_execute(r, 2, out, sizeof out);
		assert(k > 24 && out[0] == DL_ST_OK && out[1] == ids[i]);
	}
	printf("Menu descriptors verified: %zu rows\n", n - 2);
	r[0] = 2; r[1] = UI_SET_BRIGHTNESS;
	put32(r + 2, 100); put32(r + 6, 70);
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_OK);
	assert(ui_svc_setting_get(UI_SET_BRIGHTNESS) == 70);
	// Stale, invalid, transmitting and foreign-storage writes are refused.
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_REFUSED);
	put32(r + 2, 70); put32(r + 6, 101);
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_REFUSED);
	put32(r + 6, 80); tx = true;
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_REFUSED);
	tx = false; region = STORAGE_REGION_FOREIGN;
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_REFUSED);
	region = STORAGE_REGION_OURS; busy = true;
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_BUSY);
	busy = false;
	assert(ui_svc_setting_get(UI_SET_BRIGHTNESS) == 70);
	r[1] = UI_SET_PRIVACY_KEY;
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_UNAVAILABLE);
#if CONFIG_POCSAG
	r[0] = 1; r[1] = UI_SET_PAGER_BAUD;
	size_t pager_len = ui_cps_settings_execute(r, 2, out, sizeof out);
	assert(pager_len > 24 && out[0] == DL_ST_OK);
	printf("PAGER_DESC ");
	for (size_t k = 1; k < pager_len; k++) printf("%02x", out[k]);
	puts("");
	r[0] = 2; r[1] = UI_SET_PAGER_BAUD;
	put32(r + 2, 1200); put32(r + 6, 2400);
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_OK);
	assert(ui_svc_setting_get(UI_SET_PAGER_BAUD) == 2400);
	put32(r + 2, 2400); put32(r + 6, 0);
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_OK);
	assert(ui_svc_setting_get(UI_SET_PAGER_BAUD) == 0);
	r[1] = UI_SET_PAGER_CAPCODE;
	put32(r + 2, (uint32_t)-1); put32(r + 6, 1234567);
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_OK);
	assert(ui_svc_setting_get(UI_SET_PAGER_CAPCODE) == 1234567);
	put32(r + 2, 1234567); put32(r + 6, 2097152);
	assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_REFUSED);
#endif
#if CONFIG_MDC1200
	const uint8_t mdc_ids[] = { UI_SET_MDC_RX, UI_SET_MDC_ID, UI_SET_MDC_TX };
	const uint32_t values[] = { 1, 65535, 3 };
	for (unsigned i = 0; i < 3; i++) {
		r[0] = 1; r[1] = mdc_ids[i];
		size_t len = ui_cps_settings_execute(r, 2, out, sizeof out);
		assert(len > 24 && out[0] == DL_ST_OK);
		printf("MDC_DESC ");
		for (size_t k = 1; k < len; k++) printf("%02x", out[k]);
		puts("");
		r[0] = 2; put32(r + 2, 0); put32(r + 6, values[i]);
		assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_OK);
		assert(ui_svc_setting_get(mdc_ids[i]) == (int32_t)values[i]);
		put32(r + 2, values[i]); put32(r + 6, values[i] + 1);
		assert(ui_cps_settings_execute(r, 10, out, sizeof out) == 1 && out[0] == DL_ST_REFUSED);
	}
#endif
	r[0] = 3;
	assert(ui_cps_settings_execute(r, 1, out, sizeof out) == 6 && out[0] == DL_ST_OK && out[1] == 0);
	puts("CPS settings menu: descriptor, edit, stale, range, TX, foreign storage, busy, secret and status checks passed");
	return 0;
}
