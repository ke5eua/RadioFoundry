// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#include "config.h"
#if CONFIG_POCSAG
#include "pocsag_rx.h"
#include "pocsag_demod.h"
#include "aprs/aprs_int.h"
#include "settings/settings.h"
#include "hal_time.h"
#include <string.h>

#define HISTORY 4
static const uint16_t rates[] = { 512, 1200, 2400 };
static pocsag_demod_t demod[3];
static uint8_t chosen; // 3 while searching at all three rates
static pocsag_view_t view = { .best_sync = 33 };
static bool manual, background, auto_rate;
#define PAGER_EQ_MAX 16u
static const hal_baseband_t *raw_tap;
static int16_t eq_history[PAGER_EQ_MAX];
static uint8_t eq_pos;

static uint8_t count_of(uint32_t meta)
{
	uint8_t n = meta & 7u;
	return n <= HISTORY ? n : 0;
}

static void received(void *ctx, const pocsag_message_t *m)
{
	(void)ctx;
	settings_t *s = settings_begin();
	uint32_t meta = s->pager_meta;
	uint8_t head = (meta >> 3) & 3u, count = count_of(meta);
	s->pager_inbox[head] = *m;
	s->pager_meta = (count < HISTORY ? count + 1u : HISTORY) |
		(((head + 1u) % HISTORY) << 3) | (meta & 0xf00u) | (1u << (8u + head));
	settings_end(hal_millis());
	LOCK();
	view.total++;
	UNLOCK();
}

void pocsag_rx_request(bool on, uint16_t baud, uint32_t capcode)
{
	LOCK();
	manual = on;
	view.requested = manual || background;
	view.baud = baud;
	view.filter = capcode;
	UNLOCK();
}

void pocsag_rx_background(bool on, uint16_t baud, uint32_t capcode)
{
	LOCK();
	background = on;
	view.requested = manual || background;
	view.baud = baud;
	view.filter = capcode;
	UNLOCK();
}

void pocsag_rx_view(pocsag_view_t *out)
{
	LOCK();
	*out = view;
	UNLOCK();
	uint32_t meta = SETTINGS_FIELD(pager_meta);
	out->count = count_of(meta);
	out->unread = 0;
	for (uint8_t i = 0; i < out->count; i++) {
		uint8_t slot = (((meta >> 3) & 3u) + HISTORY - 1u - i) % HISTORY;
		if (meta & (1u << (8u + slot))) out->unread++;
	}
}

static bool message(uint8_t newest, pocsag_message_t *out, bool mark)
{
	settings_t *s = settings_begin();
	uint32_t meta = s->pager_meta;
	bool ok = newest < count_of(meta);
	if (ok) {
		uint8_t slot = (((meta >> 3) & 3u) + HISTORY - 1u - newest) % HISTORY;
		*out = s->pager_inbox[slot];
		out->text[POCSAG_TEXT_MAX] = 0;
		if (mark) s->pager_meta &= ~(1u << (8u + slot));
	}
	settings_end(hal_millis());
	return ok;
}

bool pocsag_rx_message(uint8_t newest, pocsag_message_t *out) { return message(newest, out, false); }
bool pocsag_rx_open_message(uint8_t newest, pocsag_message_t *out) { return message(newest, out, true); }

void pocsag_rx_rf(int16_t rssi_dbm)
{
	LOCK();
	view.rssi_dbm = rssi_dbm;
	UNLOCK();
}

void pocsag_rx_capture_status(bool eligible, bool supported)
{
	LOCK();
	view.eligible = eligible;
	view.supported = supported;
	UNLOCK();
}

void pocsag_rx_start_failed(void)
{
	LOCK();
	view.start_failures++;
	UNLOCK();
}

static void detected(uint16_t baud)
{
	LOCK();
	view.detected = baud;
	UNLOCK();
}

bool pocsag_rx_begin(uint32_t hz, uint32_t rate, uint16_t baud, uint32_t capcode)
{
	chosen = 3;
	auto_rate = baud == 0;
	for (uint8_t i = 0; i < 3; i++) {
		if (baud == 0 || baud == rates[i]) {
			if (!pocsag_demod_init(&demod[i], rate, rates[i], capcode, received, NULL))
				return false;
			if (baud) chosen = i;
		}
	}
	if (baud && chosen == 3) return false;
	LOCK();
	view.hz = hz;
	view.rate = rate;
	view.active = true;
	view.raw = false;
	raw_tap = NULL;
	view.detected = baud;
	view.synced = view.polarity_known = false;
	UNLOCK();
	return true;
}

bool pocsag_rx_raw(const hal_baseband_t *tap)
{
	if (!tap || tap->rx_channels != 1 || tap->rx_eq_n > PAGER_EQ_MAX ||
	    (tap->rx_eq_n && !tap->rx_eq) || tap->rx_slope_hz || tap->rx_hp_hz)
		return false; // only flat, single-channel taps in this implementation
	raw_tap = tap;
	memset(eq_history, 0, sizeof eq_history);
	eq_pos = 0;
	LOCK();
	view.raw = true;
	UNLOCK();
	return true;
}

void pocsag_rx_raw_audio(int16_t *pcm, uint16_t n)
{
	const hal_baseband_t *tap = raw_tap;
	if (tap && tap->rx_eq_n) {
		const uint8_t taps = tap->rx_eq_n;
		for (uint16_t k = 0; k < n; k++) {
			eq_history[eq_pos] = pcm[k];
			int64_t v = 0;
			uint8_t at = eq_pos;
			for (uint8_t j = 0; j < taps; j++) {
				v += (int32_t)tap->rx_eq[j] * eq_history[at];
				at = at ? at - 1u : taps - 1u;
			}
			if (++eq_pos == taps) eq_pos = 0;
			v >>= 14;
			pcm[k] = v > 32767 ? 32767 : v < -32768 ? -32768 : (int16_t)v;
		}
	}
	pocsag_rx_audio(pcm, n);
}

void pocsag_rx_end(void)
{
	LOCK();
	raw_tap = NULL;
	view.raw = false;
	view.active = false;
	view.synced = false;
	view.detected = 0;
	UNLOCK();
}

static void search(void)
{
	for (uint8_t i = 0; i < 3; i++) pocsag_demod_gap(&demod[i]);
	chosen = 3;
	detected(0);
}

void pocsag_rx_gap(void)
{
	memset(eq_history, 0, sizeof eq_history);
	eq_pos = 0;
	if (auto_rate) search();
	else if (chosen < 3) pocsag_demod_gap(&demod[chosen]);
	LOCK();
	view.gaps++;
	view.synced = false;
	UNLOCK();
}

static void diagnostic_block(const int16_t *pcm, uint16_t n)
{
	uint16_t peak = 0;
	for (uint16_t k = 0; k < n; k++) {
		uint16_t mag = pcm[k] < 0 ? -(int32_t)pcm[k] : pcm[k];
		if (mag > peak) peak = mag;
	}
	LOCK();
	view.samples += n;
	if (peak > view.peak) view.peak = peak;
	// In Auto, preamble candidates can occur at more than one symbol rate.
	for (uint8_t i = 0; i < 3; i++) {
		if (!auto_rate && i != chosen) continue;
		pocsag_t *d = &demod[i].decoder;
		view.preambles += d->preambles;
		view.syncs += d->syncs;
		view.fuzzy_syncs += d->fuzzy_syncs;
		if (d->best_sync < view.best_sync) view.best_sync = d->best_sync;
		d->fuzzy_syncs = 0;
		view.valid += d->valid;
		view.invalid += d->invalid;
		d->preambles = d->syncs = d->valid = d->invalid = 0;
	}
	view.synced = chosen < 3 && demod[chosen].decoder.synced;
	if (view.synced) {
		view.inverted = demod[chosen].decoder.inverted;
		view.polarity_known = true;
	}
	UNLOCK();
}

void pocsag_rx_audio(const int16_t *pcm, uint16_t n)
{
	if (chosen < 3) {
		pocsag_demod_pcm(&demod[chosen], pcm, n);
		diagnostic_block(pcm, n);
		if (auto_rate && !demod[chosen].decoder.synced) search();
		return;
	}
	// A valid batch sync selects the rate before any payload can be delivered.
	for (uint16_t k = 0; k < n; k++) {
		for (uint8_t i = 0; i < 3; i++) {
			pocsag_demod_pcm(&demod[i], &pcm[k], 1);
			if (demod[i].decoder.synced) {
				chosen = i;
				detected(rates[i]);
				pocsag_demod_pcm(&demod[i], pcm + k + 1, n - k - 1);
				diagnostic_block(pcm, n);
				return;
			}
		}
	}
	diagnostic_block(pcm, n);
}
#endif
