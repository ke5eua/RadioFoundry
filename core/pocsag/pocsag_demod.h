// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#ifndef POCSAG_DEMOD_H
#define POCSAG_DEMOD_H
#include "pocsag.h"

// Binary FSK discriminator samples, positive or negative polarity.
typedef struct {
	pocsag_t decoder;
	uint32_t rate, baud, phase;
	int32_t mean, smooth, envelope;
	int32_t previous;
	bool have_previous, high;
} pocsag_demod_t;

bool pocsag_demod_init(pocsag_demod_t *d, uint32_t rate, uint32_t baud,
		       uint32_t capcode, pocsag_message_fn receive, void *ctx);
void pocsag_demod_gap(pocsag_demod_t *d);
void pocsag_demod_pcm(pocsag_demod_t *d, const int16_t *pcm, uint16_t n);
#endif
