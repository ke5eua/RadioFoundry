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
		if (used == 80) { pocsag_rx_audio(pcm, used); used = 0; }
		phase += baud;
		if (phase >= 8000) { phase -= 8000; bit++; }
	}
	if (used) pocsag_rx_audio(pcm, used);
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
	pocsag_rx_request(true, 0, POCSAG_CAPCODE_ALL);
	pocsag_rx_request(false, 0, POCSAG_CAPCODE_ALL);
	pocsag_rx_view(&v);
	assert(v.requested); // closing the tool does not disable the channel
	const uint16_t rates[] = {512, 1200, 2400, 512, 2400};
	for (unsigned i=0; i<5; i++) {
		assert(pocsag_rx_begin(145250000, 8000, 0, POCSAG_CAPCODE_ALL));
		page(rates[i], 1234560 + 8*i, i & 1u);
		pocsag_rx_view(&v);
		assert(v.total == i+1 && v.detected == rates[i]);
		assert(v.count == (i < 4 ? i+1 : 4) && v.unread == v.count);
		pocsag_rx_gap();
		pocsag_rx_view(&v);
		assert(v.detected == 0);
		pocsag_rx_end();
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
	puts("POCSAG auto-rate, both polarities, background request, persistent inbox, unread and filter passed");
}
