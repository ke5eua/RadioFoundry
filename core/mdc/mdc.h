// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#ifndef MDC_H
#define MDC_H

#include <stdbool.h>
#include <stdint.h>

#define MDC_BAUD 1200u
#define MDC_MARK_HZ 1200u
#define MDC_SPACE_HZ 1800u
#define MDC_BITS 208u
#define MDC_BYTES (MDC_BITS / 8u)
#define MDC_BLOCK_BYTES 14u

typedef struct {
	uint16_t id;
	uint8_t op, arg;
} mdc_message_t;

typedef void (*mdc_receive_fn)(void *ctx, const mdc_message_t *message);

// Packed tones, least-significant bit first per byte, 1 = mark, 0 = space.
void mdc_encode(const mdc_message_t *m, uint8_t tones[MDC_BYTES]);

typedef struct {
	uint64_t shift;
	uint8_t block[MDC_BLOCK_BYTES];
	uint8_t bits;
	bool locked, inverted, previous;
	mdc_receive_fn receive;
	void *ctx;
} mdc_decoder_t;

void mdc_init(mdc_decoder_t *d, mdc_receive_fn receive, void *ctx);
void mdc_bit(mdc_decoder_t *d, bool mark);
#endif
