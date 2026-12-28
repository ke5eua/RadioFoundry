// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr.
// Independent speaker enable routing on the owner's DB25-D. Output pins
// are active low. Only the built-in amplifier is left warm between sounds.
#ifndef DB25D_SPEAKER_ROUTE_H
#define DB25D_SPEAKER_ROUTE_H

#include <stdbool.h>
#include <stdint.h>

#define DB25D_AMP_BODY  (1u << 0)
#define DB25D_AMP_MIC   (1u << 1)

static inline uint8_t db25d_speaker_route(bool handset, bool allowed, bool playing, bool warm)
{
	if (!allowed) {
		return 0;
	}
	if (handset) {
		return playing ? DB25D_AMP_MIC : 0;
	}
	return playing || warm ? DB25D_AMP_BODY : 0;
}

#endif
