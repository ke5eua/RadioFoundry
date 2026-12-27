// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// The repeater list's reader (core/codeplug/rpt_list.c, docs/spec/repeater-list.md) on a file: netWriteTest.py builds
// files, runs this on them and checks what it prints against its own reading of them.
//   rptListTest FILE                       the count, then each record: call, receive Hz, name
//   rptListTest FILE near LAT LON KM [MASK]  the hits: record, meters, bearing
//   rptListTest FILE find TEXT [MASK]      the hits: record
//   rptListTest FILE flash                 the file read from a simulated data flash, as the radio reads it
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codeplug/rpt_list.h"
#include "board.h"
#include "sim/sim_flash.h"

static const hal_flash_map_t map = { .openfw_eeprom = 0u, .openfw_flash = 0x20000u, .openfw_end = 0x1120000u, .repeater_addr = 0x1100000u };
static band_t bands[] = { { 136000000u, 174000000u, true }, { 400000000u, 480000000u, true } };
const board_t board = { .name = "test", .bands = bands, .band_count = 2, .flash = &sim_flash };

void storage_lock(void) {}
void storage_unlock(void) {}
static uint8_t file[RPT_LIST_SIZE];

static void list_all(void)
{
	printf("%u repeaters\n", rpt_list_count());
	for (uint16_t i = 0; i < rpt_list_count(); i++) {
		rpt_t r;
		if (!rpt_list_get(i, &r)) {
			printf("record %u unreadable\n", i);
			continue;
		}
		printf("%-8s %lu %s|%ld %ld %lu %u %u.%u %d %u %d %d %d\n", r.call, (unsigned long)r.rx_hz, r.name,
		       (long)r.lat_e7, (long)r.lon_e7, (unsigned long)r.tx_hz, r.modes, r.tone.type, r.tone.value, r.tsql,
		       r.nac, r.cc, r.exact, r.off_air);
	}
}

int main(int argc, char **argv)
{
	if (argc < 2) {
		fprintf(stderr, "usage: rptListTest FILE [near LAT LON KM [MASK] | find TEXT [MASK] | flash]\n");
		return 2;
	}
	FILE *f = fopen(argv[1], "rb");
	if (f == NULL) {
		perror(argv[1]);
		return 2;
	}
	size_t len = fread(file, 1, sizeof file, f);
	fclose(f);
	if (argc >= 3 && strcmp(argv[2], "flash") == 0) {
		sim_flash_create(0x1260000u, &map);
		uint32_t at = map.openfw_end - RPT_LIST_SIZE;
		if (rpt_list_base() != 0x1100000u) return 1;
		if (!sim_flash.write(at, file, (uint32_t)len)) {
			printf("flash write failed\n");
			return 1;
		}
		if (!rpt_list_init()) {
			printf("no list in the flash\n");
			return 1;
		}
		list_all();
		// A damaged byte: no list
		uint8_t b = 0;
		(void)sim_flash.read(at + 70u, &b, 1);
		sim_flash_data[at + 70u] = (uint8_t)(b ^ 0x01u);
		printf("damaged: %s\n", rpt_list_init() ? "read" : "refused");
		static hal_flash_map_t short_map; short_map = map; short_map.openfw_end = 0x120000u;
		sim_flash.map = &short_map;
		if (rpt_list_base() != 0 || rpt_list_init()) return 1;
		puts("short map: refused");
		sim_flash_free();
		return 0;
	}
	rpt_list_use_mem(file, (uint32_t)len);
	if (argc == 2) {
		list_all();
		return 0;
	}
	rpt_hit_t hits[400];
	uint16_t n = 0;
	if (strcmp(argv[2], "near") == 0 && argc >= 6) {
		int32_t lat = (int32_t)(atof(argv[3]) * 1e7), lon = (int32_t)(atof(argv[4]) * 1e7);
		n = rpt_list_near(lat, lon, (uint16_t)atoi(argv[5]), argc > 6 ? (uint8_t)atoi(argv[6]) : 0, argc > 7 ? (rpt_service_t)atoi(argv[7]) : RPT_SERVICE_ALL, hits, 400);
	} else if (strcmp(argv[2], "find") == 0 && argc >= 4) {
		n = rpt_list_find(argv[3], argc > 4 ? (uint8_t)atoi(argv[4]) : 0, argc > 5 ? (rpt_service_t)atoi(argv[5]) : RPT_SERVICE_ALL, false, 0, 0, hits, 400);
	} else {
		fprintf(stderr, "rptListTest: unknown command\n");
		return 2;
	}
	printf("%u hits\n", n);
	for (uint16_t i = 0; i < n; i++)
		printf("%u %lu %u\n", hits[i].index, (unsigned long)hits[i].m, hits[i].bearing);
	return 0;
}
