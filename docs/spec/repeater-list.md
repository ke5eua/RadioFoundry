<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
# The repeater list

`CONFIG_REPEATER_LIST`; `core/codeplug/rpt_list.c` reads it, `core/ui/ui_rpt.c` is its screen, `tools/repeaters/upload.py` loads it.

A list of repeaters with their positions, frequencies and modes, for finding the ones near the radio and trying them.
It is not part of the programming: it is not in the codeplug, a codeplug write leaves it alone, and the radio only
reads it.

## 1. Where it is

The board flash map reserves the last 128 KiB (`RPT_LIST_SIZE`) of its full open-firmware data area. The ID
database stops below this reservation. On a shortened flash map the repeater list is unavailable. The directory
uploader verifies the feature, checks the flash map, invalidates the header, writes the records and writes the
header last. It reads back the blocks to verify them. The screen checks the header each time it opens.

Older ID database writers may not recognize the reservation; back up the codeplug and use a compatible CPS.

## 2. The file

All numbers little endian; each section starts on a multiple of 4 at the offset the header gives.

| Octet | Size | Header field |
|---|---|---|
| 0 | 4 | `RLst` |
| 4 | 1 | version, 1 |
| 5 | 1 | header size, 64 |
| 6 | 2 | 0 |
| 8 | 4 | records (at most 65,535) |
| 12 | 4 | when it was built, Unix seconds |
| 16, 20, 24, 28, 32 | 4 each | offsets of the band table, the records, the call sign index, the name offsets, the name pool |
| 36 | 2 | names |
| 38 | 2 | 0 |
| 40 | 4 | file size |
| 44 | 4 | CRC-32 (IEEE) of octets 64 to the size |
| 48 | 16 | source label, ASCII, NUL padded |

A file whose magic, version, header size, offsets or CRC is wrong is no list.

**Band table:** 181 counts of 2 octets. The records are sorted by latitude band (band *b* holds latitudes *b* − 90 to
*b* − 89; 90 N is in band 179), then by longitude. Entry *b* is the first record of band *b*, entry 180 the count.

**Record (24 octets):**

| Octet | Size | Field |
|---|---|---|
| 0 | 3 | latitude, signed, degrees × 2²³ / 90 |
| 3 | 3 | longitude, signed, degrees × 2²³ / 180 |
| 6 | 3 | output frequency (what the radio receives), 125 Hz units |
| 9 | 2 | input − output, signed, 1.25 kHz units; −32768: not listed |
| 11 | 6 | call sign: 8 characters of `" -./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"`, base 40, first character most significant, big endian. The alphabet is in ASCII order, so the values sort as the text does. A D-STAR module is the 8th character |
| 17 | 1 | modes: bit 0 FM, 1 D-STAR, 2 DMR, 3 P25, 4 NXDN, 5 YSF, 6 M17, 7 another |
| 18 | 1 | tone: index 1-51 into the CTCSS list (67.0 to 254.1 Hz) or 1-104 into the DCS list (023 to 754), as bits 2-3 of the flags say; 0 none |
| 19 | 2 | bits 0-3 DMR color code or M17 CAN (when flag bit 5), bits 4-15 P25 NAC |
| 21 | 1 | flags: bit 0 the position is the site's (else a town's), 1 listed as off the air, 2-3 tone (0 none, 1 CTCSS sent, 2 CTCSS sent and decoded, 3 DCS), 4 DCS inverted, 5 a color code or CAN is given |
| 22 | 2 | name number |

**Call sign index:** one record number of 2 octets per record, sorted by the 6-octet call sign, then the frequency.

**Names:** 3-octet offsets into the pool; each name is a length octet and up to 24 octets of text (ASCII and Latin-1).

## 3. Searches

- **Near a position:** the bands that a circle of the radius can touch, in each a binary search for the west edge of
  the longitude window and a read to its east edge (two windows across 180°), then the great-circle distance
  (`aprs_distance_m`). The nearest first, at most the count asked for.
- **Text:** call signs that start with it (two binary searches in the index: the text padded with spaces, then with
  Z), then names that hold it (case ignored), from a pass over the records that reads a name once for a run of
  records sharing it.

## 4. The screens (Tools > HAM repeaters and GMRS repeaters)

The two screens share the same directory and file format. GMRS contains FM records on the eight 462 MHz repeater
output channels with the corresponding input frequency or no listed input. Other records remain in the legacy HAM
view. The GMRS screen only offers FM. Try and Add allow transmission on listed inputs within the board’s transmit bands. Unknown inputs and off-air listings remain receive-only. The service filter is applied
before the nearest-result limit and to both callsign and name searches.

The list opens on the repeaters near the position `ui_svc_position` gives (the GPS fix, or the fixed position), nearest
first: the radius grows from 25 km (50, 100, 300, 1000) until the list has 8. Each row is the call sign (with a
D-STAR module, "Q1ABC B"), a short mode name (DV for D-STAR; "+" when there are more) and the distance and direction.

| Row | Does |
|---|---|
| Search call or name | text entry; the list becomes what the text finds. Back clears it |
| Modes | All, or one mode of the build: the rows of the others are left out |
| End try | while a repeater is tried: back where the radio was |
| A repeater | its screen |

The firmware only displays modes that are present in the current build; fields for other modes are retained by the file format.

A repeater's screen: **Try** (the mode on the right), **Add to channels**, **Mode** (steps through the repeater's modes
this radio has), then the output, the input, the tone (FM), color code (DMR), NAC (P25), the distance and direction, the name, and whether the position is the site's or a town's.

**Try** (`radio_req_try`, `radio.h`): the radio core puts the VFO's own settings and talk target aside, tunes the VFO
to the repeater in the mode picked (FM: its tone, and tone squelch when it sends the tone; DMR: its color code,
timeslot 2, talkgroup 9), and saves nothing while it
lasts (`persist` returns at once). Home names it ("Trying Q1ABC B"; "TRY" where Home has no zone line), and Quick's
title too. PTT keys it as any VFO: a repeater whose input the radio can't transmit on is tried receive only.

The try ends, and the VFO's own settings come back with the channel or VFO the radio was on, with:

- the knob or an arrow on Home, End try in the list (`radio_req_try_end`);
- a channel step, a zone or channel pick, the VFO key, a scan or dual watch;
- a codeplug write (`reload`), such as Add to channels;
- a power cycle (nothing of it was saved).

**Add to channels:** a new channel at the lowest free number (`codeplug_free_channel`), named the call sign (with the
mode when the repeater has several: "Q1ABC DMR"), in the mode picked with what the list gives (P25: NAC; DMR: talkgroup 9's contact when there is one), put at the end of the zone in use
(`ZONE_OP_INSERT`). A toast says the number and the zone.

## 5. Making a file

`tools/repeaters/rptlist.py` builds a file from CSV files in one common form, and reads one back:

```sh
python3 tools/repeaters/rptlist.py build mine.csv --bands 144-148,420-450 --out repeaters.rlst
python3 tools/repeaters/rptlist.py near repeaters.rlst 42.36,-71.06 --km 40
python3 tools/repeaters/upload.py repeaters.rlst --port PORT --yes
```

The columns (found by name; lines starting with `#` are skipped):

`call, name, lat, lon, exact, freq_mhz, input_mhz, modes, tone_mode, tone, dmr_cc, p25_nac, m17_can, on_air, source`

- `modes` joins mode names with `+` (`fm+dmr`): `fm`, `dstar`, `dmr`, `p25`, `nxdn`, `ysf`, `m17`.
- `tone_mode` is `tone`, `tsql` or `dcs`; `p25_nac` is hexadecimal.
- A D-STAR repeater's module letter is the eighth character of `call` ("Q1ABC  B"; one space before it is enough).

`build` keeps the first row of each call sign and frequency pair. It merges the modes of later rows for that pair and
fills in what the first row lacks (a later row's exact position replaces an approximate one). Its filters:
`--near LAT,LON --km N`, `--modes dstar,dmr` and `--bands` in MHz (144-148,420-450 for a radio without 23 cm). It
prints what it rounded, merged or left out. `show`, `near`, `find` and `carray` read a file back.

The CSV can be written by hand or by a script from any list one has the right to use; no list ships with the
firmware. `tests/host/sim/sim_repeaters.csv` is a made-up one (Q-prefix call signs, which are never issued).

## 6. Tests

- `rptListTest` (host): the reader on a file, a search's hits, and the file read from a simulated data flash; a
  damaged octet is refused.
- `radioCoreTestAir`: temporary tune and restoration of the original radio context.
- `rptlistToolTest.py`: `rptlist.py` fields, tones and positions; a file's round trip, size and damage; near and
  call sign searches against a brute force one; merging; and that `sim_repeaters.c` is the carray of the sample.
