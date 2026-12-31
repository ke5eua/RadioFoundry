// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#include "pocsag.h"
#include <string.h>

#define SYNC 0x7cd215d8u
#define IDLE 0x7a89c197u

// Combine the BCH remainder and overall parity into one syndrome.
static uint16_t syndrome(uint32_t word)
{
	uint32_t parity = word;
	parity ^= parity >> 16;
	parity ^= parity >> 8;
	parity ^= parity >> 4;
	parity ^= parity >> 2;
	parity ^= parity >> 1;
	uint32_t r = word >> 1;
	for (int bit = 30; bit >= 10; bit--)
		if (r & (1u << bit))
			r ^= 0x769u << (bit - 10);
	return (uint16_t)((r << 1) | (parity & 1u));
}

bool pocsag_correct(uint32_t *word)
{
	uint16_t error = syndrome(*word);
	if (!error)
		return true;
	// Generate single-bit syndromes by shifting the polynomial remainder.
	// There is no need for a large syndrome lookup table on the radio.
	uint16_t s[32];
	s[0] = 1;
	uint16_t r = 1;
	for (unsigned i = 1; i < 32; i++) {
		s[i] = (uint16_t)((r << 1) | 1u);
		r <<= 1;
		if (r & 0x400u)
			r ^= 0x769u;
	}
	for (unsigned i = 0; i < 32; i++) {
		if (s[i] == error) {
			*word ^= 1u << i;
			return true;
		}
		for (unsigned j = 0; j < i; j++) {
			if ((s[i] ^ s[j]) == error) {
				*word ^= (1u << i) | (1u << j);
				return true;
			}
		}
	}
	return false;
}

void pocsag_init(pocsag_t *d, uint32_t capcode, pocsag_message_fn receive, void *ctx)
{
	memset(d, 0, sizeof(*d));
	d->filter = capcode;
	d->best_sync = 33; // No complete 32-bit candidate yet.
	d->receive = receive;
	d->ctx = ctx;
}

void pocsag_reset(pocsag_t *d)
{
	pocsag_init(d, d->filter, d->receive, d->ctx);
}

static void finish(pocsag_t *d)
{
	if (!d->active)
		return;
	if (d->message.function == 0)
		while (d->length && d->message.text[d->length - 1] == ' ')
			d->message.text[--d->length] = 0;
	if (d->receive)
		d->receive(d->ctx, &d->message);
	d->active = false;
}

static void append(pocsag_t *d, char c)
{
	if (d->length == POCSAG_TEXT_MAX) {
		d->message.truncated = true;
		return;
	}
	d->message.text[d->length++] = c;
	d->message.text[d->length] = 0;
}

static void payload(pocsag_t *d, uint32_t word)
{
	static const char numeric[] = "0123456789?U -()";
	unsigned width = d->message.function == 0 ? 4 : 7;
	if (d->message.function != 0 && d->message.function != 3)
		return; // Functions 1 and 2 have no standard text representation.
	for (int i = 30; i >= 11 && !d->ended; i--) {
		d->character |= ((word >> i) & 1u) << d->character_bits;
		if (++d->character_bits == width) {
			uint8_t c = d->character;
			if (width == 4)
				append(d, numeric[c]);
			else if (c == 0 || c == 3 || c == 4)
				d->ended = true;
			else
				append(d, c >= 32 && c < 127 ? (char)c : ' ');
			d->character = d->character_bits = 0;
		}
	}
}

static void codeword(pocsag_t *d, uint32_t word)
{
	if (!pocsag_correct(&word)) {
		d->invalid++;
		d->active = false; // Do not display potentially incorrect or misattributed data.
		return;
	}
	d->valid++;
	if (word >> 31) {
		if (d->active)
			payload(d, word);
		return;
	}
	finish(d);
	if (word == IDLE)
		return;
	uint32_t capcode = ((word >> 10) & 0x1ffff8u) | (d->word >> 1);
	if (d->filter != POCSAG_CAPCODE_ALL && d->filter != capcode)
		return;
	memset(&d->message, 0, sizeof(d->message));
	d->message.capcode = capcode;
	d->message.function = (word >> 11) & 3u;
	d->character = d->character_bits = d->length = 0;
	d->active = true;
	d->ended = false;
}

static uint8_t distance(uint32_t word)
{
	// Parallel bit count, constant cost even when searching unsynchronized.
	word -= (word >> 1) & 0x55555555u;
	word = (word & 0x33333333u) + ((word >> 2) & 0x33333333u);
	word = (word + (word >> 4)) & 0x0f0f0f0fu;
	word += word >> 8;
	return (uint8_t)((word + (word >> 16)) & 0x3fu);
}

void pocsag_bit(pocsag_t *d, bool bit)
{
	if (d->preamble_window) d->preamble_window--;
	// Keep a short acquisition window after an alternating preamble. Exact
	// sync can also acquire midstream; near matches require preamble evidence.
	if ((d->shift & 1u) != bit) {
		if (d->alternating < 64 && ++d->alternating == 64 && !d->synced)
			d->preambles++;
		if (d->alternating == 64 && !d->synced) d->preamble_window = 96;
	} else d->alternating = 0;
	d->shift = (d->shift << 1) | bit;
	if (!d->synced) {
		if (d->search_bits < 32 && ++d->search_bits < 32) return;
		uint8_t n = distance(d->shift ^ SYNC);
		uint8_t best = n > 16 ? 32 - n : n;
		if (best < d->best_sync) d->best_sync = best;
		if (best == 0 || (best <= 2 && d->preamble_window)) {
			d->inverted = n > 16;
			d->synced = true;
			d->syncs++;
			if (best) d->fuzzy_syncs++;
			d->preamble_window = 0;
			d->word = d->bits = 0;
		}
		return;
	}
	if (++d->bits != 32)
		return;
	d->bits = 0;
	uint32_t word = d->inverted ? ~d->shift : d->shift;
	if (d->word == 16) {
		uint8_t n = distance(word ^ SYNC);
		if (n <= 2) {
			d->word = 0; // Messages may span batches.
			d->syncs++;
			if (n) d->fuzzy_syncs++;
		} else {
			d->active = false;
			d->synced = false;
			d->search_bits = 0;
		}
		return;
	}
	codeword(d, word);
	d->word++;
}
