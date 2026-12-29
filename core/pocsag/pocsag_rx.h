// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#ifndef POCSAG_RX_H
#define POCSAG_RX_H
#include "pocsag.h"

typedef struct {
	uint32_t hz, total, gaps;
	uint32_t filter;
	uint16_t baud, detected;
	uint8_t count, unread;
	bool requested, active;
} pocsag_view_t;

// UI requests and snapshots are serialized using the capture owner's lock.
void pocsag_rx_request(bool on, uint16_t baud, uint32_t capcode);
void pocsag_rx_background(bool on, uint16_t baud, uint32_t capcode);
void pocsag_rx_view(pocsag_view_t *out);
bool pocsag_rx_message(uint8_t newest, pocsag_message_t *out);
bool pocsag_rx_open_message(uint8_t newest, pocsag_message_t *out);
// Radio-task capture lifecycle.
bool pocsag_rx_begin(uint32_t hz, uint32_t rate, uint16_t baud, uint32_t capcode);
void pocsag_rx_end(void);
void pocsag_rx_gap(void);
void pocsag_rx_audio(const int16_t *pcm, uint16_t n);
#endif
