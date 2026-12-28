// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA)
#ifndef MDC_RX_H
#define MDC_RX_H
#include "mdc.h"

typedef struct {
	mdc_message_t message;
	uint32_t hz, ms;
} mdc_heard_t;

bool mdc_rx_begin(uint32_t hz, uint32_t rate);
void mdc_rx_end(void);
bool mdc_rx_active(void);
void mdc_rx_audio(const int16_t *pcm, uint16_t n, uint32_t now_ms);
uint8_t mdc_rx_count(void);
bool mdc_rx_heard(uint8_t newest, mdc_heard_t *out);
#endif
