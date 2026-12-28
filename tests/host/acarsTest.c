// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA) (changes)
#include "acars/acars.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265358979323846
static unsigned checks, failures, received;
static acars_message_t message;
static acars_decoder_t decoder;
#define CHECK(x) do { ++checks; if (!(x)) { ++failures; fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #x); } } while (0)
static void got(const uint8_t *p, uint16_t n, void *ctx)
{
	(void)ctx;
	CHECK(acars_parse(p, n, &message));
	received++;
}
static uint8_t parity(uint8_t v)
{
	unsigned count = 0;
	for (unsigned i = 0; i < 7; ++i) count += (v >> i) & 1u;
	return v | ((count % 2u == 0) ? 128u : 0u);
}
// Independent MSB feedback register, with bit-order reversal on output.
static uint16_t reference_crc(const uint8_t *p, size_t n)
{
	uint16_t r = 0, out = 0;
	while (n--) {
		uint8_t b = *p++;
		for (unsigned j = 0; j < 8; ++j) {
			unsigned bit = ((b >> j) ^ (r >> 15)) & 1u;
			r = (uint16_t)(r << 1);
			if (bit) r ^= 0x1021u;
		}
	}
	for (unsigned j = 0; j < 16; ++j) out = (uint16_t)((out << 1) | ((r >> j) & 1u));
	return out;
}
static unsigned randstate = 1;
static double noise(void)
{
	randstate = randstate * 1664525u + 1013904223u;
	return ((double)(randstate >> 8) / 8388608.0) - 1.;
}
static uint8_t bytes[300];
static uint16_t frequency[2600];
static double phases[2601];
static int16_t samples[10000];
static void run(double shift, double phase, double snr, double ppm, bool bad, bool gap, bool longmsg)
{
	// Fictional aircraft and payload, no recorded signals.
	const char head[] = "2.N123XXAH10\002M01AXX1234";
	const char payload[] = "TEST POSITION REPORT";
	uint16_t n = 0;
	for (unsigned i = 0; i < 25; i++) bytes[n++] = 255u;
	bytes[n++] = parity('+'); bytes[n++] = parity('*');
	bytes[n++] = parity(0x16); bytes[n++] = parity(0x16); bytes[n++] = parity(1);
	unsigned body = n;
	for (unsigned j = 0; j < sizeof head - 1; ++j) bytes[n++] = parity((uint8_t)head[j]);
	for (unsigned j = 0; j < (longmsg ? 210u : sizeof payload - 1); ++j)
		bytes[n++] = parity((uint8_t)payload[j % (sizeof payload - 1)]);
	bytes[n++] = parity(3);
	uint16_t crc = reference_crc(bytes+body, n-body);
	bytes[n++] = (uint8_t)crc; bytes[n++] = (uint8_t)(crc >> 8); bytes[n++] = 127;
	if (bad) bytes[body+4] ^= 3u; // same parity, wrong CRC
	uint8_t prev = 1;
	for (unsigned k = 0; k < n*8u; k++) {
		uint8_t bit = (bytes[k/8] >> (k%8)) & 1u;
		frequency[k] = bit == prev ? 2400u : 1200u;
		prev = bit;
	}
	phases[0] = phase;
	for (unsigned k = 0; k < n*8u; k++) phases[k+1] = phases[k] + 2*PI*frequency[k]/2400.;
	// Compute each sample from the continuous phase at its exact time.
	double scale = 2400./ACARS_RATE * (1.0 + ppm*1e-6);
	unsigned count = 0;
	for (unsigned t = 0; t < sizeof samples/sizeof samples[0]; t++) {
		double time = (t-shift)*scale;
		if (time >= n*8u+8u) break;
		double v = 0;
		if (time >= 0 && time < n*8u) {
			unsigned k = (unsigned)time;
			v = sin(phases[k] + (time-k) * 2*PI*frequency[k]/2400.);
		}
		v = v * 12000 + noise()*12000*snr + 250;
		samples[count++] = (int16_t)v;
	}
	received = 0; acars_init(&decoder, got, NULL);
	for (unsigned p=0; p<count;) {
		unsigned k = 37u + (p%137u);
		if (k > count-p) k = count-p;
		if (gap && p < count/2u && p+k >= count/2u) {
			acars_feed(&decoder, samples+p, count/2u-p);
			acars_gap(&decoder);
			p=count/2u+40u;
			continue;
		}
		acars_feed(&decoder, samples+p, k); p+=k;
	}
	if (received != ((!bad && !gap) ? 1u : 0u))
		fprintf(stderr, "phase %g offset %g noise %g ppm %g len %u: got %u good %u bad %u\n",phase, shift, snr, ppm,n,received,decoder.good,decoder.bad);
	CHECK(received == ((!bad && !gap) ? 1u : 0u));
	if (!bad && !gap && received) {
		CHECK(!strcmp(message.registration, ".N123XX"));
		CHECK(!strcmp(message.label, "H1"));
		CHECK(!strcmp(message.flight, "XX1234"));
		CHECK(!strncmp(message.text, payload, sizeof payload - 1));
	}
}
int main(void)
{
	CHECK(acars_crc((const uint8_t *)"123456789", 9) == 0x2189u);
	CHECK(acars_frequency(131550000u) && !acars_frequency(146520000u));
	for (unsigned i=0; i<10; i++) {
		run(i*0.37+31.0, 0, 0, 0, false, false, false);
		run(i*0.23+31.0, i*0.61, 0.11, 100, false, false, true);
		run(i*0.29+31.0, i*0.69, 0.11, -100, false, false, true);
	}
	run(31.0, 0, 0, 0, true, false, false);
	run(31.0, 0, 0, 0, false, true, false);
	printf("ACARS: %u checks, %u failed\n", checks, failures);
	return failures != 0;
}
