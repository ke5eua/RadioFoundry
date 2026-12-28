<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA) -->

# POCSAG receive

The optional `CONFIG_POCSAG` tool decodes radio-paging code No. 1 described in
[ITU-R M.584-2, Annex I](https://www.itu.int/rec/R-REC-M.584-2-199711-I/en).
It has no transmit path.

The radio task reuses the FM sample capture owned by APRS. When the user opens
Tools > POCSAG RX on an FM receive-only channel, it decodes samples at the
selected 512, 1200 or 2400 bit/s rate. APRS cannot start an RF job during a pager
session. Leaving the tool, changing channels or losing samples releases or resets
the capture. An ordinary FM channel with transmit enabled does not start it.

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
a four-message RAM inbox is not persisted across power cycles.

The baud rate and capcode filter are persistent settings. A capcode of -1 in
Settings or CPS means all addresses; otherwise it is 0 through 2097151.
The offline CPS settings protocol exports both using the normal settings
descriptors. An old settings record defaults to all addresses at 1200 bit/s.

Host tests inject synthesized codewords and discriminator PCM at all three
rates, exercise capture ownership and dropped samples, and check CPS settings
descriptors. Physical radio reception remains experimental.
