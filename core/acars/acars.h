// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA) (changes)
#ifndef RFOUNDRY_ACARS_H
#define RFOUNDRY_ACARS_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define ACARS_RATE 8000u
#define ACARS_LANES 10u
#define ACARS_FRAME_MAX 235u
#define ACARS_FIR 7u
#define ACARS_HISTORY 8u
typedef void (*acars_frame_fn)(const uint8_t *data, uint16_t len, void *ctx);
typedef struct {
	int16_t i, q;
	uint32_t sync;
	uint16_t crc, len;
	uint8_t bit, bits, byte, stage;
	bool have;
	uint8_t frame[ACARS_FRAME_MAX];
} acars_lane_t;

typedef struct {
	acars_lane_t lane[ACARS_LANES];
	int16_t fir_i[ACARS_FIR], fir_q[ACARS_FIR];
	int16_t last_i, last_q;
	uint8_t osc, pos, timing;
	uint32_t samples, last_good, good, bad;
	acars_frame_fn callback;
	void *ctx;
} acars_decoder_t;

void acars_init(acars_decoder_t *d, acars_frame_fn cb, void *ctx);
void acars_feed(acars_decoder_t *d, const int16_t *pcm, size_t count);
void acars_gap(acars_decoder_t *d); // discontinuous sample stream; never join two bursts
uint16_t acars_crc(const uint8_t *bytes, size_t n);
extern const uint32_t acars_frequencies[];
extern const uint8_t acars_frequency_count;
bool acars_frequency(uint32_t hz);

typedef struct {
	uint32_t hz, heard_ms;
	char registration[8], label[3], flight[7];
	char text[221];
	char mode, block;
} acars_message_t;

bool acars_parse(const uint8_t *frame, uint16_t n, acars_message_t *out);
#endif
