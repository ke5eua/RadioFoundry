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

The demodulator tracks DC offset and symbol transitions. It expects discriminator
PCM; a radio's FM audio filtering and coupling can distort the NRZ waveform,
especially at the lower rate. Bench reception through each board's audio path
has not been verified.

The bit-stream decoder looks for batch synchronization in either polarity,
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
