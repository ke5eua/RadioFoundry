// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA) (changes)
#ifndef RFOUNDRY_ACARS_RX_H
#define RFOUNDRY_ACARS_RX_H
#include "acars/acars.h"
typedef struct {
	uint32_t hz, samples, valid, gaps;
	uint16_t peak;
	uint8_t count;
	bool active;
} acars_view_t;
// The APRS PCM owner calls these from the radio task.
void acars_rx_begin(uint32_t hz);
void acars_rx_end(void);
void acars_rx_gap(void);
void acars_rx_audio(const int16_t *pcm, uint16_t n, uint32_t now_ms);
// The UI gets short snapshots; no live pointer to radio task data.
void acars_rx_view(acars_view_t *out);
bool acars_rx_message(uint8_t newest_first, acars_message_t *out);
#endif
