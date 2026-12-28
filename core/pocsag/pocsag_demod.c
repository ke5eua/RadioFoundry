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
		// Slow DC tracking over the alternating preamble; leave long symbol runs intact.
		d->mean += ((int32_t)pcm[i] * 256 - d->mean) / 256;
		int32_t value = (int32_t)pcm[i] - d->mean / 256;
		bool high = value >= 0;
		uint32_t next = d->phase + d->baud;
		if (d->have_previous && high != d->high) {
			// Linear interpolation of a zero crossing places the symbol boundary
			// between the two samples rather than at the later sample.
			uint32_t a = d->previous < 0 ? -(int32_t)d->previous : d->previous;
			uint32_t b = value < 0 ? -value : value;
			if (a + b)
				next = (b * d->baud) / (a + b);
		}
		if (d->phase < d->rate / 2 && next >= d->rate / 2)
			pocsag_bit(&d->decoder, high);
		d->phase = next >= d->rate ? next - d->rate : next;
		d->previous = value > 32767 ? 32767 : value < -32768 ? -32768 : (int16_t)value;
		d->high = high;
		d->have_previous = true;
	}
}
