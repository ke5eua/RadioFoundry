<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA) -->

# POCSAG receive

The optional `CONFIG_POCSAG` tool decodes radio-paging code No. 1 described in
[ITU-R M.584-2, Annex I](https://www.itu.int/rec/R-REC-M.584-2-199711-I/en).
It has no transmit path.

The radio task reuses the FM sample capture owned by APRS. Opening Tools > POCSAG RX
requests manual reception. A plain receive-only FM memory with POCSAG RX enabled
also requests reception, independent of the screen. It works only while tuned to
that memory, not while scanning, dual watching, in AM or broadcast FM, or while a
host owns the receiver. APRS cannot start an RF job during active reception and
the battery saver cannot sleep a paging channel. Leaving the tool releases only
the manual request. Leaving the channel or losing samples releases or resets
the capture. Transmit-capable channels never start the decoder.

The baud setting accepts 512, 1200, 2400 or Auto. Auto runs three symbol clocks
until one acquires batch synchronization, then decodes only at that rate until
sync is lost or capture resets. This prevents duplicate pages from the same
batch. The selected rate is displayed while synchronized.

The demodulator tracks DC offset, uses shallow smoothing and an adaptive
hysteresis threshold for transition detection, and adjusts a monotonic symbol
clock toward the observed transitions. It samples the signal at symbol centers.
Where the receive capture exposes a flat-response option, paging requests it
only while the capture is active. The normal voice response returns on release
or failed start. The remaining analog coupling can still distort NRZ symbols;
bench reception through each board's audio path has not been verified.

The bit-stream decoder looks for batch synchronization in either polarity.
Exact sync can acquire midstream; a sync with one or two bit errors can acquire
only within 96 bits of a candidate preamble of 64 alternating bits. Once locked,
the expected batch boundary also accepts up to two sync bit errors. The decoder
corrects up to two errors per BCH codeword including overall parity, reconstructs
21-bit capcodes from the address and frame, and joins messages across batches.
It discards unfinished messages after an uncorrectable codeword or capture gap.
Function 0 is numeric; function 3 is 7-bit text. Other functions show the address
without interpreting nonstandard data. Text is limited to 160 characters;
the newest four messages and their unread flags are written through the existing settings ring.
Opening a page marks it read. The Home envelope counts unread pages together with
other unread messages; the existing Message tone setting controls the audible alert.
The normal two-second settings save delay applies, and flash must be writable.

The baud rate and capcode filter are persistent radio-wide settings. The per-memory flag
uses SFR byte B bits 5–4 = 1 only on plain receive-only FM records (see
[open firmware codeplug](open-firmware-cps.md)). A capcode of -1 in
Settings or CPS means all addresses; otherwise it is 0 through 2097151.
The offline CPS settings protocol exports both using the normal settings
descriptors. An old settings record defaults to all addresses at 1200 bit/s.

Host tests inject synthesized codewords and discriminator PCM at all three
rates, exercise automatic detection, capture ownership, dropped samples and flash
reload, and check CPS settings
descriptors. Physical radio reception remains experimental.

## Receiver diagnostics

From Tools > POCSAG RX, select Diagnostics. Capture reports Active, Blocked
(the current receive mode is ineligible), Unavailable (the audio capture is
unsupported), or Waiting (capture is eligible but has not started). RSSI is the
radio's receiver reading in dBm. Sample rate and RX baud are the actual capture
rate and selected/detected bit rate. Sync lock and polarity report decoder state;
the last observed polarity remains visible until the next capture starts.

Samples, maximum absolute PCM amplitude, preamble candidates (64 alternating
bits), batch sync words, valid/corrected codewords, uncorrectable codewords,
capture gaps, failed starts and received pages are counters or peaks since boot.
Auto can count preamble candidates independently at more than one bit rate.
Best sync errors is the lowest Hamming distance to a complete sync candidate
in either polarity since boot (a dash until data arrives); Near syncs counts
accepted non-exact sync words. A low distance alone is not evidence of valid RF.
These diagnostics are volatile and do not change the codeplug or settings layout.
