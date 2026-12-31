// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#ifndef POCSAG_H
#define POCSAG_H

#include <stdbool.h>
#include <stdint.h>

// Bit-stream decoder, ITU-R M.584-2 Annex I. Feed one recovered bit at a time.
#define POCSAG_TEXT_MAX 160
#define POCSAG_CAPCODE_ALL UINT32_MAX

typedef struct {
	uint32_t capcode;
	uint8_t function;
	bool truncated;
	char text[POCSAG_TEXT_MAX + 1];
} pocsag_message_t;

typedef void (*pocsag_message_fn)(void *ctx, const pocsag_message_t *message);

typedef struct {
	pocsag_message_fn receive;
	void *ctx;
	uint32_t filter, shift;
	uint32_t preambles, syncs, valid, invalid;
	uint8_t alternating, preamble_window, search_bits, best_sync;
	uint32_t fuzzy_syncs;
	pocsag_message_t message;
	uint8_t bits, word, character, character_bits, length;
	bool synced, inverted, active, ended;
} pocsag_t;

void pocsag_init(pocsag_t *d, uint32_t capcode, pocsag_message_fn receive, void *ctx);
// Discard an unfinished message after a sample gap or frequency change.
void pocsag_reset(pocsag_t *d);
void pocsag_bit(pocsag_t *d, bool bit);
// Correct up to two erroneous bits in a BCH(31,21) + even parity codeword.
bool pocsag_correct(uint32_t *word);

#endif
