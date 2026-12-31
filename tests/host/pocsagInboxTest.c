// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "storage/storage.h"
#include "settings/settings.h"
#include "pocsag/pocsag_rx.h"
#include "sim/sim_flash.h"

static const hal_flash_map_t map = {
	.settings_addr = 0x11000u, .settings_size = 0x8000u, .journal_addr = 0x19000u,
	.openfw_eeprom = 0, .openfw_flash = 0x20000u, .openfw_end = 0x40000u,
};
const board_t board = { .name = "pager test", .flash = &sim_flash };
static void noop(void) {}
void (*aprs_lock_fn)(void) = noop;
void (*aprs_unlock_fn)(void) = noop;
void storage_lock(void) {}
void storage_unlock(void) {}
void storage_quick_lock(void) {}
void storage_quick_unlock(void) {}
uint32_t hal_millis(void) { return 1000; }

static uint32_t encode(uint32_t info)
{
	uint32_t r = info << 10;
	for (int i = 30; i >= 10; i--)
		if (r & (1u << i)) r ^= 0x769u << (i - 10);
	uint32_t w = (info << 11) | (r << 1);
	unsigned parity = 0;
	for (unsigned i = 1; i < 32; i++) parity ^= (w >> i) & 1u;
	return w | parity;
}

static bool raw_input;
static void feed(int16_t *pcm, uint16_t n) { if (raw_input) pocsag_rx_raw_audio(pcm, n); else pocsag_rx_audio(pcm, n); }

static void page(unsigned baud, uint32_t capcode, bool invert)
{
	uint32_t w[17];
	for (unsigned i = 0; i < 17; i++) w[i] = 0x7a89c197u;
	w[0] = 0x7cd215d8u;
	w[1] = encode((capcode >> 3) << 2);
	w[2] = encode(0x184c2au); // 12345
	uint32_t phase = 0;
	unsigned bit = 0;
	int16_t pcm[80];
	unsigned used = 0;
	while (bit < 576 + 17 * 32) {
		bool high = bit < 576 ? (bit & 1u) != 0 : ((w[(bit-576)/32] >> (31-(bit-576)%32)) & 1u) != 0;
		pcm[used++] = (high != invert ? 6000 : -6000) + 600;
		if (used == 80) { feed(pcm, used); used = 0; }
		phase += baud;
		if (phase >= 8000) { phase -= 8000; bit++; }
	}
	if (used) feed(pcm, used);
}

int main(void)
{
	sim_flash_create(0x40000u, &map);
	assert(storage_init());
	settings_init();
	pocsag_rx_background(true, 0, POCSAG_CAPCODE_ALL);
	pocsag_view_t v;
	pocsag_rx_view(&v);
	assert(v.requested && v.unread == 0);
	pocsag_rx_rf(-73);
	pocsag_rx_capture_status(true, true);
	pocsag_rx_start_failed();
	pocsag_rx_view(&v);
	assert(v.rssi_dbm == -73 && v.eligible && v.supported && v.start_failures == 1);
	uint32_t previous_samples = 0, previous_syncs = 0, previous_valid = 0;
	pocsag_rx_request(true, 0, POCSAG_CAPCODE_ALL);
	pocsag_rx_request(false, 0, POCSAG_CAPCODE_ALL);
	pocsag_rx_view(&v);
	assert(v.requested); // closing the tool does not disable the channel
	const uint16_t rates[] = {512, 1200, 2400, 512, 2400};
	for (unsigned i=0; i<5; i++) {
		assert(pocsag_rx_begin(145250000, 8000, 0, POCSAG_CAPCODE_ALL));
		// Exercise both board FIRs with all three rates on a known signal.
		static const int16_t eq[2][8] = {
			{-573,1664,-6427,27833,-7438,1919,-463,-130},
			{-711,2291,-7732,26366,-3784,54,342,-442},
		};
		hal_baseband_t tap = { .rx_rate_hz=8000, .rx_channels=1, .rx_eq=eq[i&1u], .rx_eq_n=8, .rx_eq_at=3 };
		raw_input = true;
		assert(pocsag_rx_raw(&tap));
		page(rates[i], 1234560 + 8*i, i & 1u);
		pocsag_rx_view(&v);
		assert(v.total == i+1 && v.detected == rates[i]);
		assert(v.active && v.rate == 8000 && v.samples > previous_samples);
		assert(v.raw && v.peak >= 6600 && v.preambles > 0 && v.syncs > previous_syncs);
		assert(v.synced && v.polarity_known && v.inverted == !!(i & 1u));
		assert(v.valid > previous_valid && v.invalid == 0);
		previous_samples = v.samples;
		previous_syncs = v.syncs;
		previous_valid = v.valid;
		assert(v.count == (i < 4 ? i+1 : 4) && v.unread == v.count);
		pocsag_rx_gap();
		pocsag_rx_view(&v);
		assert(v.detected == 0 && !v.synced && v.gaps == i + 1 && v.samples == previous_samples);
		pocsag_rx_end();
		raw_input = false;
	}
	pocsag_message_t m;
	assert(pocsag_rx_message(0,&m) && m.capcode == 1234592 && !strcmp(m.text,"12345"));
	assert(pocsag_rx_message(3,&m) && m.capcode == 1234568);
	assert(pocsag_rx_open_message(0,&m));
	assert(settings_flush());
	sim_flash_power_on();
	assert(storage_init());
	settings_init();
	pocsag_rx_view(&v);
	assert(v.count == 4 && v.unread == 3);
	assert(pocsag_rx_message(0,&m) && m.capcode == 1234592 && !strcmp(m.text,"12345"));
	assert(pocsag_rx_open_message(0,&m)); // idempotent
	pocsag_rx_view(&v);
	assert(v.unread == 3);
	assert(pocsag_rx_open_message(1,&m));
	sim_flash_cut_after(100);
	assert(!settings_flush());
	sim_flash_power_on();
	assert(storage_init());
	settings_init();
	pocsag_rx_view(&v);
	assert(v.count == 4 && v.unread == 3); // torn multi-page save retains the last committed set
	assert(pocsag_rx_begin(145250000,8000,0,1234560));
	page(1200,1234568,false);
	pocsag_rx_view(&v);
	assert(v.total == 5); // different capcode rejected in auto mode
	pocsag_rx_end();
	pocsag_rx_background(false,0,POCSAG_CAPCODE_ALL);
	pocsag_rx_view(&v);
	assert(!v.requested);
	sim_flash_free();
	puts("POCSAG diagnostics, auto-rate, both polarities, background request, persistent inbox, unread and filter passed");
}
