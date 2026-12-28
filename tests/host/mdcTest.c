// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#include "../../core/mdc/mdc.h"
#include "aprs/afsk.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned messages;
static mdc_message_t heard;

static void receive(void *ctx, const mdc_message_t *m)
{
	(void)ctx;
	heard = *m;
	messages++;
}

static void pass(const uint8_t *tones)
{
	mdc_decoder_t d;
	mdc_init(&d, receive, NULL);
	for (unsigned i = 0; i < MDC_BITS; i++)
		mdc_bit(&d, (tones[i / 8] >> (i % 8)) & 1u);
}

static mdc_decoder_t decoder[AFSK_PATHS];
static void bit(unsigned path, bool mark, void *ctx)
{
	(void)ctx;
	mdc_bit(&decoder[path], mark);
}

static void pcm_test(uint32_t rate)
{
	static afsk_demod_t demod;
	afsk_mod_t mod;
	uint8_t tones[MDC_BYTES];
	mdc_message_t tx = { 0x1234, 1, 0x80 };
	mdc_encode(&tx, tones);
	for (unsigned i = 0; i < AFSK_PATHS; i++) mdc_init(&decoder[i], receive, NULL);
	assert(afsk_demod_tones_init(&demod, rate, MDC_SPACE_HZ, bit, NULL));
	afsk_mod_init(&mod, rate);
	afsk_mod_space(&mod, MDC_SPACE_HZ);
	unsigned before = messages;
	int16_t samples[64];
	size_t n;
	while ((n = afsk_mod(&mod, tones, MDC_BITS, 18000, samples, 64)) != 0)
		afsk_demod(&demod, samples, n);
	memset(samples, 0, sizeof samples);
	afsk_demod(&demod, samples, 64);
	assert(messages > before && heard.id == tx.id && heard.op == tx.op && heard.arg == tx.arg);
}

int main(void)
{
	// Literal logical burst from GopherTrunk v1.5.3 interoperability vector,
	// converted independently to differential tones below.
	static const uint8_t wire[MDC_BYTES] = {
		0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x07,0x09,0x2a,0x44,0x6f,
		0x8e,0x94,0x2a,0x2e,0x06,0x99,0x22,0x04,0x00,0x1c,0x18,0xa2,0x2c,0x88
	};
	uint8_t expected[MDC_BYTES] = {0}, actual[MDC_BYTES];
	bool prev = false;
	for (unsigned i = 0; i < MDC_BITS; i++) {
		bool b = (wire[i/8] >> (7-i%8)) & 1u;
		if (b == prev) expected[i/8] |= 1u << (i%8);
		prev = b;
	}
	mdc_message_t m = { 0x1234, 1, 0x80 };
	mdc_encode(&m, actual);
	assert(!memcmp(expected, actual, sizeof actual));
	pass(expected);
	assert(messages == 1 && heard.id == 0x1234 && heard.op == 1 && heard.arg == 0x80);
	// Opposite differential initial state (e.g. receiver joins mid-preamble).
	expected[0] ^= 1u;
	pass(expected);
	assert(messages == 2 && heard.id == 0x1234);
	// Invert one wire data bit: two adjacent differential tone bits flip.
	expected[12] ^= 3u;
	pass(expected);
	assert(messages == 3 && heard.id == 0x1234);
	// Damage several unrelated information bits: must not deliver a false ID.
	expected[12] ^= 3u;
	for (unsigned i = 0; i < 7; i++) expected[12+i] ^= 0x33u;
	pass(expected);
	assert(messages == 3);
	m.arg = 0;
	m.id = 0xabcd;
	mdc_encode(&m, actual);
	pass(actual);
	assert(messages == 4 && heard.id == m.id && heard.arg == 0);
	pcm_test(8000);
	pcm_test(9600);
	puts("MDC: independent wire vector, differential polarity, CRC, single-bit correction and PTT ID passed");
}
