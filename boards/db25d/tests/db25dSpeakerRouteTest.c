// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr.
#include <assert.h>
#include <stdio.h>
#include "../speaker_route.h"

int main(void)
{
	for (unsigned state = 0; state < 16; ++state) {
		bool handset = (state & 1u) != 0;
		bool allowed = (state & 2u) != 0;
		bool playing = (state & 4u) != 0;
		bool warm = (state & 8u) != 0;
		uint8_t actual = db25d_speaker_route(handset, allowed, playing, warm);
		assert(actual != (DB25D_AMP_BODY | DB25D_AMP_MIC));
		assert(actual == (!allowed ? 0 : handset ? (playing ? DB25D_AMP_MIC : 0) :
			                ((playing || warm) ? DB25D_AMP_BODY : 0)));
	}
	puts("DB25-D speaker routing: all 16 states passed");
	return 0;
}
