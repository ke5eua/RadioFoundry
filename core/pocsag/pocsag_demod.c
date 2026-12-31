// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#include "pocsag_demod.h"
#include <string.h>

bool pocsag_demod_init(pocsag_demod_t *d, uint32_t rate, uint32_t baud,
		       uint32_t capcode, pocsag_message_fn receive, void *ctx)
{
	if ((baud != 512 && baud != 1200 && baud != 2400) || rate < 3 * baud || rate > 48000)
		return false;
	memset(d, 0, sizeof(*d));
	d->rate = rate;
	d->baud = baud;
	pocsag_init(&d->decoder, capcode, receive, ctx);
	return true;
}

void pocsag_demod_gap(pocsag_demod_t *d)
{
	(void)pocsag_demod_init(d, d->rate, d->baud, d->decoder.filter,
				d->decoder.receive, d->decoder.ctx);
}

void pocsag_demod_pcm(pocsag_demod_t *d, const int16_t *pcm, uint16_t n)
{
	if (!d->rate)
		return;
	for (uint16_t i = 0; i < n; i++) {
		// Remove slowly changing offset without tracking individual symbols.
		int32_t sample = (int32_t)pcm[i] * 256;
		if (!d->have_previous) d->mean = sample;
		d->mean += (sample - d->mean) / 256;
		int32_t centered = (sample - d->mean) / 256;
		// A shallow low-pass suppresses impulsive noise without smearing 2400 baud.
		d->smooth += (centered - d->smooth) * 3 / 4;
		int32_t value = d->smooth;
		int32_t mag = value < 0 ? -value : value;
		d->envelope += (mag - d->envelope) / 16;
		int32_t threshold = d->envelope / 8;
		if (threshold < 16) threshold = 16;
		bool high = value > threshold ? true : value < -threshold ? false : d->high;
		// The NCO wraps at the center of each symbol. Transitions occur half
		// a symbol away from that strobe. A proportional correction pulls
		// the clock toward an edge but never generates an extra strobe.
		int32_t step = (int32_t)d->baud;
		if (d->have_previous && high != d->high) {
			int32_t edge = high ? threshold : -threshold;
			int32_t delta = value - d->previous;
			int32_t elapsed = delta ? (value - edge) * (int32_t)d->baud / delta : 0;
			if (elapsed < 0) elapsed = 0;
			if (elapsed > (int32_t)d->baud) elapsed = d->baud;
			int32_t phase = (int32_t)d->phase + step - elapsed;
			if (phase >= (int32_t)d->rate) phase -= d->rate;
			int32_t error = (int32_t)d->rate / 2 - phase;
			int32_t limit = (int32_t)d->baud / 2;
			int32_t adjust = error / (d->decoder.synced ? 4 : 2);
			if (adjust > limit) adjust = limit;
			if (adjust < -limit) adjust = -limit;
			step += adjust;
		}
		uint32_t next = d->phase + (uint32_t)step;
		if (next >= d->rate) {
			next -= d->rate;
			// Use the actual center sample, not the hysteresis state used by the PLL.
			pocsag_bit(&d->decoder, value >= 0);
		}
		d->phase = next;
		d->previous = value;
		d->high = high;
		d->have_previous = true;
	}
}
