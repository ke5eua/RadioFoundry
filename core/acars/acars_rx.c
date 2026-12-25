// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA) (changes)
#include "config.h"
#if CONFIG_ACARS
#include "acars/acars_rx.h"
#include "aprs/aprs_int.h" // capture owner's task lock, no RTOS dependency in decoder
#include <string.h>

static acars_decoder_t decoder;
static acars_view_t view;
static acars_message_t history[ACARS_HISTORY], scratch;
static uint8_t head;
static uint32_t heard_ms, tuned_hz;

static void received(const uint8_t *frame, uint16_t len, void *ctx)
{
	(void)ctx;
	if (!acars_parse(frame, len, &scratch))
		return;
	scratch.hz = tuned_hz;
	scratch.heard_ms = heard_ms;
	LOCK();
	history[head] = scratch;
	head = (uint8_t)((head + 1u) % ACARS_HISTORY);
	if (view.count < ACARS_HISTORY) view.count++;
	view.valid++;
	UNLOCK();
}

void acars_rx_begin(uint32_t hz)
{
	acars_init(&decoder, received, NULL);
	tuned_hz = hz;
	LOCK();
	view.hz = hz; view.active = true;
	view.peak = 0; view.samples = 0; view.gaps = 0;
	UNLOCK();
}

void acars_rx_end(void)
{
	LOCK();
	view.active = false;
	UNLOCK();
}

void acars_rx_gap(void)
{
	acars_gap(&decoder);
	LOCK();
	view.gaps++;
	UNLOCK();
}

void acars_rx_audio(const int16_t *pcm, uint16_t n, uint32_t now_ms)
{
	heard_ms = now_ms;
	uint16_t peak = 0;
	for (uint16_t i = 0; i < n; ++i) {
		uint16_t a = (uint16_t)(pcm[i] < 0 ? -(int32_t)pcm[i] : pcm[i]);
		if (a > peak) peak = a;
	}
	acars_feed(&decoder, pcm, n);
	LOCK();
	view.samples += n;
	if (peak > view.peak) view.peak = peak;
	UNLOCK();
}

void acars_rx_view(acars_view_t *out)
{
	LOCK();
	*out = view;
	UNLOCK();
}

bool acars_rx_message(uint8_t i, acars_message_t *out)
{
	LOCK();
	bool ok = i < view.count;
	if (ok) *out = history[(head + ACARS_HISTORY - 1u - i) % ACARS_HISTORY];
	UNLOCK();
	return ok;
}
#endif
