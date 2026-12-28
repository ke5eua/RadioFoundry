// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
// Protocol facts: GopherTrunk v1.5.3 MDC1200 package documentation (Apache-2.0).
// Independent implementation; see docs/spec/mdc1200.md for provenance.
#include "mdc.h"
#include <string.h>

#define SYNC UINT64_C(0x07092a446f)
#define MASK UINT64_C(0xffffffffff)

static uint16_t crc(const uint8_t *p)
{
	uint16_t r = 0;
	for (unsigned i = 0; i < 4; i++) {
		r ^= p[i];
		for (unsigned b = 0; b < 8; b++)
			r = (uint16_t)((r >> 1) ^ ((r & 1u) ? 0x8408u : 0));
	}
	return (uint16_t)~r;
}

static unsigned bit_at(const uint8_t *p, unsigned b)
{
	return (p[b / 8] >> (b % 8)) & 1u;
}

static void write_bit(uint8_t *p, unsigned b, bool v)
{
	uint8_t mask = (uint8_t)(1u << (b % 8));
	if (v) p[b / 8] |= mask;
	else p[b / 8] &= (uint8_t)~mask;
}

static void parity(uint8_t *block)
{
	unsigned reg = 0;
	for (unsigned i = 0; i < 56; i++) {
		reg = (reg << 1) | bit_at(block, i);
		unsigned t = reg & 0x65u; // taps at delays 0, 2, 5, 6
		t ^= t >> 4;
		t ^= t >> 2;
		t ^= t >> 1;
		write_bit(block, i + 56, t & 1u);
	}
}

static void tone(uint8_t *tones, unsigned i, bool data, bool *previous)
{
	write_bit(tones, i, data == *previous);
	*previous = data;
}

void mdc_encode(const mdc_message_t *m, uint8_t tones[MDC_BYTES])
{
	uint8_t block[MDC_BLOCK_BYTES] = { m->op, m->arg, (uint8_t)(m->id >> 8), (uint8_t)m->id };
	uint16_t check = crc(block);
	block[4] = (uint8_t)check;
	block[5] = (uint8_t)(check >> 8);
	parity(block);
	memset(tones, 0, MDC_BYTES);
	bool previous = false;
	for (unsigned i = 0; i < 56; i++)
		tone(tones, i, (i & 1u) != 0, &previous);
	for (unsigned i = 0; i < 40; i++)
		tone(tones, 56 + i, (SYNC >> (39 - i)) & 1u, &previous);
	for (unsigned i = 0; i < 112; i++) {
		unsigned logical = (i % 16) * 7 + i / 16;
		tone(tones, 96 + i, bit_at(block, logical), &previous);
	}
}

static bool valid(const uint8_t *b)
{
	return crc(b) == ((uint16_t)b[4] | ((uint16_t)b[5] << 8));
}

static unsigned distance(uint64_t v)
{
	unsigned n = 0;
	while (v) {
		v &= v - 1;
		n++;
	}
	return n;
}

// Single information-bit correction, accepted only on CRC and parity agreement.
// A correct header is useful even if the parity part was corrupted in the air.
static bool recover(uint8_t *block)
{
	if (valid(block)) return true;
	uint8_t expected[MDC_BLOCK_BYTES];
	for (unsigned i = 0; i < 48; i++) {
		block[i / 8] ^= 1u << (i % 8);
		if (valid(block)) {
			memcpy(expected, block, sizeof expected);
			parity(expected);
			if (memcmp(expected + 7, block + 7, 7) == 0)
				return true;
		}
		block[i / 8] ^= 1u << (i % 8);
	}
	return false;
}

void mdc_init(mdc_decoder_t *d, mdc_receive_fn receive, void *ctx)
{
	memset(d, 0, sizeof(*d));
	d->receive = receive;
	d->ctx = ctx;
}

void mdc_bit(mdc_decoder_t *d, bool mark)
{
	bool data = mark ? d->previous : !d->previous;
	d->previous = data;
	d->shift = ((d->shift << 1) | data) & MASK;
	if (!d->locked) {
		unsigned n = distance(d->shift ^ SYNC);
		if (n <= 3 || n >= 37) {
			d->inverted = n >= 37;
			d->locked = true;
			d->bits = 0;
			memset(d->block, 0, sizeof d->block);
		}
		return;
	}
	unsigned i = d->bits++;
	write_bit(d->block, (i % 16) * 7 + i / 16, data != d->inverted);
	if (d->bits == 112) {
		d->locked = false;
		if (recover(d->block) && d->receive) {
			mdc_message_t m = { (uint16_t)((uint16_t)d->block[2] << 8 | d->block[3]),
				d->block[0], d->block[1] };
			d->receive(d->ctx, &m);
		}
	}
}
