// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA) (changes)
// Conventional VHF ACARS: 2400-baud audio MSK, 1200/2400 Hz, NRZI, odd parity,
// LSB-first characters and CRC-16/KERMIT (ARINC 618). No transmit interface.
// Protocol references: docs/spec/acars.md. Independent fixed-point implementation.
#include "acars/acars.h"
#include <string.h>

const uint32_t acars_frequencies[] = {
	131550000u, 130025000u, 129125000u, 131475000u, 130450000u,
	131125000u, 136700000u, 136750000u, 136800000u,
	131725000u, 131525000u, 131825000u, 131450000u
};
const uint8_t acars_frequency_count = sizeof(acars_frequencies) / sizeof(acars_frequencies[0]);

bool acars_frequency(uint32_t hz)
{
	for (uint8_t i = 0; i < acars_frequency_count; ++i)
		if (acars_frequencies[i] == hz)
			return true;
	return false;
}

// CRC-16/KERMIT: reflected x16+x12+x5+1, init zero, no final complement.
static uint16_t crc_byte(uint16_t rem, uint8_t byte)
{
	for (unsigned mask = 1; mask < 256; mask <<= 1) {
		bool feedback = ((rem & 1u) != 0) != ((byte & mask) != 0);
		rem >>= 1;
		if (feedback) rem ^= 0x8408u;
	}
	return rem;
}

uint16_t acars_crc(const uint8_t *bytes, size_t n)
{
	uint16_t rem = 0;
	while (n--) rem = crc_byte(rem, *bytes++);
	return rem;
}

static bool odd(uint8_t b)
{
	b ^= b >> 4; b ^= b >> 2; b ^= b >> 1;
	return (b & 1u) != 0;
}

enum { SEARCH, TEXT, CRC1, CRC2, SUFFIX };

static void lane_bit(acars_decoder_t *d, acars_lane_t *l, bool high)
{
	// A 2400 Hz symbol repeats the preceding data bit; 1200 Hz changes it.
	if (!high) l->bit ^= 1u;
	l->sync = (l->sync >> 1) | ((uint32_t)l->bit << 31);
	// * SYN SYN SOH on the wire, with parity. Either phase polarity can
	// arise from the NRZI pre-key; normalize the following bits at sync.
	if (l->stage == SEARCH) {
		if (l->sync == 0x0116162au || l->sync == ~0x0116162au) {
			if (l->sync != 0x0116162au) l->bit ^= 1u;
			l->stage = TEXT; l->bits = l->byte = 0;
			l->len = l->crc = 0;
		}
		return;
	}
	l->byte |= (uint8_t)(l->bit << l->bits);
	if (++l->bits < 8u) return;
	uint8_t b = l->byte, ch = b & 0x7fu;
	l->bits = l->byte = 0;
	if (l->stage == TEXT) {
		if (!odd(b) || l->len >= ACARS_FRAME_MAX) {
			l->stage = SEARCH;
			d->bad++;
			return;
		}
		l->frame[l->len++] = ch;
		l->crc = crc_byte(l->crc, b);
		if (ch == 0x03u || ch == 0x17u) l->stage = CRC1;
	} else if (l->stage == CRC1 || l->stage == CRC2) {
		l->crc = crc_byte(l->crc, b);
		++l->stage;
	} else {
		// A valid frame must include a DEL suffix and a complete fixed header.
		if (l->crc == 0 && b == 0x7fu && l->len >= 13u) {
			// Neighboring timing hypotheses hear the same transmission.
			if (d->good == 0 || d->samples - d->last_good > 40u) {
				d->good++;
				d->last_good = d->samples;
				if (d->callback) d->callback(l->frame, l->len, d->ctx);
			}
		} else d->bad++;
		l->stage = SEARCH;
	}
}

// 1800 Hz complex local oscillator at 8000 samples/sec (9 cycles in 40 samples).
// Q14 cosine table; a quarter-cycle offset supplies quadrature.
static const int16_t osc[40] = {
	16384,16182,15582,14598,13255,11585,9630,7438,5063,2563,
	0,-2563,-5063,-7438,-9630,-11585,-13255,-14598,-15582,-16182,
	-16384,-16182,-15582,-14598,-13255,-11585,-9630,-7438,-5063,-2563,
	0,2563,5063,7438,9630,11585,13255,14598,15582,16182
};
// Symmetric 7-tap Hamming low-pass rejects the mixer image. Q14.
static const int16_t lp[ACARS_FIR] = { -60, 641, 4163, 6894, 4163, 641, -60 };

void acars_init(acars_decoder_t *d, acars_frame_fn cb, void *ctx)
{
	memset(d, 0, sizeof *d);
	d->callback = cb;
	d->ctx = ctx;
	for (unsigned p = 0; p < ACARS_LANES; ++p) d->lane[p].bit = 1;
}

void acars_gap(acars_decoder_t *d)
{
	uint32_t good = d->good, bad = d->bad;
	acars_init(d, d->callback, d->ctx);
	d->good = good; d->bad = bad;
	// Avoid suppressing the first packet of the new contiguous stream.
	d->samples = 41u;
}

void acars_feed(acars_decoder_t *d, const int16_t *pcm, size_t count)
{
	while (count--) {
		int32_t x = *pcm++;
		d->samples++;
		d->fir_i[d->pos] = (int16_t)((x * osc[d->osc]) >> 15);
		// Multiplying by cosine and negative sine shifts to baseband.
		d->fir_q[d->pos] = (int16_t)((x * osc[(d->osc + 10u) % 40u]) >> 15);
		d->osc = (uint8_t)((d->osc + 9u) % 40u);
		int32_t si = 0, sq = 0;
		unsigned p = d->pos;
		for (unsigned k = 0; k < ACARS_FIR; ++k) {
			si += d->fir_i[p] * lp[k]; sq += d->fir_q[p] * lp[k];
			p = p ? p - 1u : ACARS_FIR - 1u;
		}
		d->pos = (uint8_t)((d->pos + 1u) % ACARS_FIR);
		int16_t i = (int16_t)(si >> 14), q = (int16_t)(sq >> 14);
		// Three interpolants per sample -> 24 kHz, ten phases per symbol.
		// The sign of the complex cross product over a symbol is its
		// frequency relative to 1800 Hz. Try every phase; CRC chooses.
		for (int j = 1; j <= 3; ++j) {
			int16_t ii = (int16_t)(d->last_i + ((int32_t)i - d->last_i) * j / 3);
			int16_t qq = (int16_t)(d->last_q + ((int32_t)q - d->last_q) * j / 3);
			acars_lane_t *l = &d->lane[d->timing];
			int32_t cross = (int32_t)l->i * qq - (int32_t)l->q * ii;
			if (l->have) lane_bit(d, l, cross >= 0);
			l->i = ii; l->q = qq; l->have = true;
			if (++d->timing == ACARS_LANES) d->timing = 0;
		}
		d->last_i = i; d->last_q = q;
	}
}

static char printable(uint8_t c)
{
	return c >= 32u && c <= 126u ? (char)c : ' ';
}

bool acars_parse(const uint8_t *p, uint16_t n, acars_message_t *out)
{
	if (n < 13u || n > ACARS_FRAME_MAX || (p[n-1] != 3u && p[n-1] != 23u))
		return false;
	memset(out, 0, sizeof *out);
	out->mode = printable(p[0]); out->block = printable(p[11]);
	for (unsigned j = 0; j < 7; ++j) out->registration[j] = printable(p[j+1]);
	out->label[0] = printable(p[9]); out->label[1] = printable(p[10]);
	// Text-less ACK blocks end immediately; downlink numeric block IDs
	// introduce four MSN and six flight ID characters after STX.
	if (p[12] == 2u) {
		unsigned j = 13;
		if (out->block >= '0' && out->block <= '9' && n >= 24u) {
			for (unsigned k = 0; k < 6; ++k) out->flight[k] = printable(p[17+k]);
			j = 23;
		}
		unsigned k = 0;
		while (j < n-1u && k < sizeof out->text - 1u) out->text[k++] = printable(p[j++]);
	} else if (n != 13u) return false;
	return true;
}
