// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#include "../../core/pocsag/pocsag.h"
#include "../../core/pocsag/pocsag_demod.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#define SYNC 0x7cd215d8u
#define IDLE 0x7a89c197u

static unsigned received;
static pocsag_message_t message;

static void receive(void *ctx, const pocsag_message_t *m)
{
	(void)ctx;
	received++;
	message = *m;
}

static uint32_t encode(uint32_t info)
{
	uint32_t remainder = info << 10;
	for (int i = 30; i >= 10; i--)
		if (remainder & (1u << i))
			remainder ^= 0x769u << (i - 10);
	uint32_t word = (info << 11) | (remainder << 1);
	unsigned parity = 0;
	for (unsigned i = 1; i < 32; i++)
		parity ^= (word >> i) & 1u;
	return word | parity;
}

static uint32_t address(uint32_t capcode, unsigned function)
{
	return encode(((capcode >> 3) << 2) | function);
}

static void send_word(pocsag_t *d, uint32_t word, bool invert)
{
	for (int bit = 31; bit >= 0; bit--)
		pocsag_bit(d, ((word >> bit) & 1u) != invert);
}

static void send_text(pocsag_t *d, const char *t, bool invert, unsigned width)
{
	uint32_t payload = 0;
	unsigned bits = 0;
	for (; *t; t++) {
		for (unsigned b = 0; b < width; b++) {
			payload = (payload << 1) | (((unsigned char)*t >> b) & 1u);
			if (++bits == 20) {
				if (d->word == 16)
					send_word(d, SYNC, invert);
				send_word(d, encode(0x100000u | payload), invert);
				bits = 0;
				payload = 0;
			}
		}
	}
	if (bits) {
		if (d->word == 16)
			send_word(d, SYNC, invert);
		send_word(d, encode(0x100000u | (payload << (20 - bits))), invert);
	}
}

static void test_page(bool invert, uint32_t filter)
{
	pocsag_t d;
	uint32_t capcode = 1234567;
	received = 0;
	pocsag_init(&d, filter, receive, NULL);
	send_word(&d, SYNC, invert);
	for (unsigned i = 0; i < 14; i++)
		send_word(&d, IDLE, invert);
	send_word(&d, address(capcode, 3) ^ (1u << 21) ^ 1u, invert);
	send_text(&d, "Hello pager!", invert, 7);
	send_word(&d, IDLE, invert);
	if (filter != capcode && filter != POCSAG_CAPCODE_ALL) {
		assert(received == 0);
		return;
	}
	assert(received == 1 && message.capcode == capcode && message.function == 3);
	assert(!strcmp(message.text, "Hello pager!"));
}

static void test_pcm(unsigned baud, bool invert)
{
	pocsag_demod_t d;
	assert(pocsag_demod_init(&d, 8000, baud, POCSAG_CAPCODE_ALL, receive, NULL));
	uint32_t words[20];
	for (unsigned i = 0; i < 20; i++) words[i] = IDLE;
	words[0] = SYNC;
	words[1] = address(1234560, 0);
	// Numeric digits 1, 2, 3, 4, 5 in reverse bit order.
	words[2] = encode(0x100000u | 0x84c2au);
	received = 0;
	uint32_t phase = 0;
	unsigned bit = 0;
	while (bit < 576 + 17 * 32) {
		bool high = bit < 576 ? (bit & 1) != 0 :
			((words[(bit - 576) / 32] >> (31 - (bit - 576) % 32)) & 1u) != 0;
		int16_t sample = (high != invert ? 6000 : -6000) + 600;
		pocsag_demod_pcm(&d, &sample, 1);
		phase += baud;
		if (phase >= 8000) { phase -= 8000; bit++; }
	}
	assert(received == 1 && message.capcode == 1234560);
	assert(!strcmp(message.text, "12345"));
	pocsag_demod_gap(&d);
}

int main(void)
{
	assert(encode(0x7a89c197u >> 11) == IDLE);
	assert(encode(SYNC >> 11) == SYNC);
	uint32_t valid = encode(0x1abcde);
	for (unsigned i = 0; i < 32; i++) {
		uint32_t w = valid ^ (1u << i);
		assert(pocsag_correct(&w) && w == valid);
		for (unsigned j = 0; j < i; j++) {
			w = valid ^ (1u << i) ^ (1u << j);
			assert(pocsag_correct(&w) && w == valid);
		}
	}
	uint32_t w = valid ^ 7u;
	assert(!pocsag_correct(&w));
	test_pcm(512, false);
	test_pcm(1200, true);
	test_pcm(2400, false);
	test_page(false, POCSAG_CAPCODE_ALL);
	test_page(true, 1234567);
	test_page(false, 1234566);
	pocsag_t d;
	pocsag_init(&d, POCSAG_CAPCODE_ALL, receive, NULL);
	received = 0;
	send_word(&d, SYNC, false);
	send_word(&d, address(1234560, 0), false);
	send_text(&d, "\001\002\003\004\014", false, 4);
	send_word(&d, IDLE, false);
	assert(received == 1 && !strcmp(message.text, "1234"));
	send_word(&d, address(1234560, 3), false);
	send_word(&d, valid ^ 7u, false);
	send_word(&d, IDLE, false);
	assert(received == 1);
	pocsag_reset(&d);
	send_word(&d, IDLE, false);
	assert(received == 1);
	puts("POCSAG: BCH correction, numeric/text messages, filtering, inverted polarity, batch crossing and loss passed");
	return 0;
}
