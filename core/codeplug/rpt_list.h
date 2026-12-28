// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// The repeater list (docs/spec/repeater-list.md): repeaters with their positions, frequencies and modes, in a file of
// its own in the data flash (a board-reserved area), read in place. Not part of the
// codeplug: it is loaded on its own (tools/net_write.py repeaters) and the radio only reads it. The UI finds the
// repeaters near a position, or by the start of a call sign or a part of a name; a repeater is tried and added to the
// channels from there (core/ui/ui_rpt.c).
#ifndef RPT_LIST_H
#define RPT_LIST_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "config.h"
#include "hal_radio.h"	// subtone_t

#define RPT_LIST_SIZE		0x20000u	// 128 KiB: reserved by the board
#define RPT_LIST_CALL		8		// call sign characters (D-STAR: the module letter is the 8th)
#define RPT_LIST_NAME_MAX	24

// Modes (the record's octet 17)
#define RPT_FM		0x01u
#define RPT_DSTAR	0x02u
#define RPT_DMR		0x04u
#define RPT_P25		0x08u
#define RPT_NXDN	0x10u
#define RPT_YSF		0x20u
#define RPT_M17		0x40u
#define RPT_OTHER	0x80u

#if CONFIG_REPEATER_LIST
uint32_t rpt_list_base(void);
typedef struct {
	uint16_t index;			// the record's number in the file
	int32_t lat_e7, lon_e7;		// degrees x 10^7
	uint32_t rx_hz;			// what the radio receives: the repeater's output
	uint32_t tx_hz;			// what the radio sends: its input; 0 = not listed (cross band)
	char call[RPT_LIST_CALL + 1];	// trailing spaces dropped; "" for an entry listed by its name only
	char name[RPT_LIST_NAME_MAX + 1];
	uint8_t modes;			// RPT_* bits
	subtone_t tone;			// FM: the tone to send (TONE_NONE when none)
	bool tsql;			// FM: the repeater sends the tone too (tone squelch on receive)
	int8_t cc;			// DMR color code or M17 CAN, -1 not listed
	uint16_t nac;			// P25 NAC, 0 not listed
	uint8_t rx_code, tx_code, timeslot;	// NXDN RAN or YSF DG-ID; DMR slot
	bool rate9600, ysf_vw;
	bool exact;			// the position is the site's (else a town's)
	bool off_air;			// listed as off the air
} rpt_t;

// Both views share the existing directory format. Other records retain the legacy HAM view.
typedef enum { RPT_SERVICE_ALL, RPT_SERVICE_HAM, RPT_SERVICE_GMRS } rpt_service_t;
bool rpt_list_is_gmrs(uint32_t rx_hz, uint32_t tx_hz, uint8_t modes);

// A search's hit: the record and how far (meters) and which way (degrees) it is; distance UINT32_MAX = not measured
typedef struct {
	uint16_t index;
	uint32_t m;
	uint16_t bearing;
} rpt_hit_t;

// Read the header again (after a write, or at start). False: no list
bool rpt_list_init(void);
// Read the list from memory instead of the flash (the simulator, host tests); NULL goes back to the flash
void rpt_list_use_mem(const uint8_t *data, uint32_t len);
// Repeaters in the list (0 without one), when it was built (Unix seconds) and its source label ("" none)
uint16_t rpt_list_count(void);
uint32_t rpt_list_built(void);
const char *rpt_list_source(void);
// Record i. False: no such record (or a read failed)
bool rpt_list_get(uint16_t i, rpt_t *out);
// The repeaters within km of (lat, lon) that have one of the modes in mask (0 = any), nearest first, at most max of
// them. Returns how many were put in hits
uint16_t rpt_list_near(int32_t lat_e7, int32_t lon_e7, uint16_t km, uint8_t mask, rpt_service_t service, rpt_hit_t *hits, uint16_t max);
// The repeaters whose call sign starts with text, then those whose name holds it (case ignored), at most max. With
// a position (have_pos), each hit's distance is filled in. Returns how many were put in hits
uint16_t rpt_list_find(const char *text, uint8_t mask, rpt_service_t service, bool have_pos, int32_t lat_e7, int32_t lon_e7, rpt_hit_t *hits,
		       uint16_t max);
#endif

#endif
