// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#ifndef POCSAG_RX_H
#define POCSAG_RX_H
#include "pocsag.h"
#include "hal_baseband.h"

typedef struct {
	uint32_t hz, total, gaps;
	uint32_t filter;
	uint32_t samples, rate, preambles, syncs, valid, invalid, start_failures;
	uint16_t peak;
	uint32_t fuzzy_syncs;
	uint8_t best_sync;
	int16_t rssi_dbm;
	bool eligible, supported, synced, inverted, polarity_known;
	uint16_t baud, detected;
	uint8_t count, unread;
	bool requested, active, raw;
} pocsag_view_t;

// UI requests and snapshots are serialized using the capture owner's lock.
void pocsag_rx_request(bool on, uint16_t baud, uint32_t capcode);
void pocsag_rx_background(bool on, uint16_t baud, uint32_t capcode);
void pocsag_rx_view(pocsag_view_t *out);
bool pocsag_rx_message(uint8_t newest, pocsag_message_t *out);
bool pocsag_rx_open_message(uint8_t newest, pocsag_message_t *out);
// Radio-task capture lifecycle.
bool pocsag_rx_begin(uint32_t hz, uint32_t rate, uint16_t baud, uint32_t capcode);
// Configure a discriminator tap's measured FIR inverse and mark capture source.
bool pocsag_rx_raw(const hal_baseband_t *tap);
void pocsag_rx_raw_audio(int16_t *pcm, uint16_t n);
void pocsag_rx_end(void);
void pocsag_rx_gap(void);
void pocsag_rx_rf(int16_t rssi_dbm);
void pocsag_rx_capture_status(bool eligible, bool supported);
void pocsag_rx_start_failed(void);
void pocsag_rx_audio(const int16_t *pcm, uint16_t n);
#endif
