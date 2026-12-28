// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#include "config.h"
#if CONFIG_MDC1200
#include "mdc_rx.h"
#include "aprs/aprs_int.h"

#define HISTORY 4u
static afsk_demod_t demod;
static mdc_decoder_t decoder[AFSK_PATHS];
static mdc_heard_t history[HISTORY];
static uint8_t head, count;
static uint32_t hz, stamp;
static bool active;

static void received(void *ctx, const mdc_message_t *m)
{
	(void)ctx;
	LOCK();
	const mdc_heard_t *last = &history[(head + HISTORY - 1u) % HISTORY];
	if (count && last->hz == hz && last->message.id == m->id && last->message.op == m->op &&
	    last->message.arg == m->arg && stamp - last->ms < 80u) {
		UNLOCK();
		return;
	}
	history[head] = (mdc_heard_t){ *m, hz, stamp };
	head = (head + 1u) % HISTORY;
	if (count < HISTORY) count++;
	UNLOCK();
}

static void tone(unsigned path, bool mark, void *ctx)
{
	(void)ctx;
	mdc_bit(&decoder[path], mark);
}

bool mdc_rx_begin(uint32_t frequency, uint32_t rate)
{
	if (!afsk_demod_tones_init(&demod, rate, MDC_SPACE_HZ, tone, NULL)) return false;
	for (unsigned i = 0; i < AFSK_PATHS; i++) mdc_init(&decoder[i], received, NULL);
	LOCK();
	hz = frequency;
	active = true;
	UNLOCK();
	return true;
}

void mdc_rx_end(void)
{
	LOCK();
	active = false;
	UNLOCK();
}

bool mdc_rx_active(void)
{
	LOCK();
	bool on = active;
	UNLOCK();
	return on;
}

void mdc_rx_audio(const int16_t *pcm, uint16_t n, uint32_t now_ms)
{
	stamp = now_ms;
	afsk_demod(&demod, pcm, n);
}

uint8_t mdc_rx_count(void)
{
	LOCK();
	uint8_t n = count;
	UNLOCK();
	return n;
}

bool mdc_rx_heard(uint8_t newest, mdc_heard_t *out)
{
	LOCK();
	bool ok = newest < count;
	if (ok) *out = history[(head + HISTORY - 1u - newest) % HISTORY];
	UNLOCK();
	return ok;
}
#endif
