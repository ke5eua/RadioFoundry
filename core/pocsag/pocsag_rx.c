// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#include "config.h"
#if CONFIG_POCSAG
#include "pocsag_rx.h"
#include "pocsag_demod.h"
#include "aprs/aprs_int.h"

#define HISTORY 4
static pocsag_demod_t demod;
static pocsag_view_t view;
static pocsag_message_t messages[HISTORY];
static uint8_t head;

static void received(void *ctx, const pocsag_message_t *m)
{
	(void)ctx;
	LOCK();
	messages[head] = *m;
	head = (head + 1u) % HISTORY;
	if (view.count < HISTORY) view.count++;
	view.total++;
	UNLOCK();
}

void pocsag_rx_request(bool on, uint16_t baud, uint32_t capcode)
{
	LOCK();
	view.requested = on;
	view.baud = baud;
	view.filter = capcode;
	UNLOCK();
}

void pocsag_rx_view(pocsag_view_t *out)
{
	LOCK();
	*out = view;
	UNLOCK();
}

bool pocsag_rx_message(uint8_t newest, pocsag_message_t *out)
{
	LOCK();
	bool ok = newest < view.count;
	if (ok) *out = messages[(head + HISTORY - 1u - newest) % HISTORY];
	UNLOCK();
	return ok;
}

bool pocsag_rx_begin(uint32_t hz, uint32_t rate, uint16_t baud, uint32_t capcode)
{
	if (!pocsag_demod_init(&demod, rate, baud, capcode, received, NULL))
		return false;
	LOCK();
	view.hz = hz;
	view.active = true;
	UNLOCK();
	return true;
}

void pocsag_rx_end(void)
{
	LOCK();
	view.active = false;
	UNLOCK();
}

void pocsag_rx_gap(void)
{
	pocsag_demod_gap(&demod);
	LOCK();
	view.gaps++;
	UNLOCK();
}

void pocsag_rx_audio(const int16_t *pcm, uint16_t n)
{
	pocsag_demod_pcm(&demod, pcm, n);
}
#endif
