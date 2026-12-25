<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA) (changes) -->

# Conventional VHF ACARS receive (experimental)

`CONFIG_ACARS` adds a receive-only conventional ACARS decoder. It needs AM receive, VFO FM, and the existing APRS RX audio capture owner. No modulator, transmitter, codeplug schema or persistent settings are added. The fixed frequency list is compiled into the firmware. Selecting a frequency from Tools tunes the normal airband AM VFO; the normal airband TX lock still applies. Decoding is automatic on these frequencies when the receiver is in AM, not scanning, not in a competing radio session, and the board offers an 8 kHz PCM stream. APRS RF beacons wait until the radio leaves an ACARS frequency.

The fixed-point demodulator shifts the audio by 1800 Hz, removes the image with a short low-pass filter, and samples ten timing hypotheses at a 24 kHz interpolated rate. Relative phase over each symbol distinguishes 1200 and 2400 Hz; the tone choice drives the NRZI bit recurrence. Each hypothesis acquires the character sync, tests odd parity, and accumulates CRC-16/KERMIT (initial remainder zero, LSB-first data including parity, excluding SOH, through ETX/ETB). Only CRC-valid, DEL-terminated blocks with a complete header are parsed. The UI retains up to eight messages (including header registration, label and numeric-downlink flight ID if present); it displays receive age rather than an assumed RTC timestamp. Messages live in RAM, never written to flash. No encrypted payload decryption or VDL Mode 2 support.

PCM capture uses the existing APRS board receive hook. The capture owner releases it before retuning and when switching to another consumer; dropped PCM halves reset demodulation. Sample count, peak and capture gaps are diagnostic counters to help confirm the audio route. The board's AM RF filter must pass both data tones. A board may select a wider receive filter for known ACARS AM channels without altering transmit or normal AM voice operation.

## Verification and limitations

Synthetic sample tests cover arbitrary initial phase, fractional sample offsets, noise, positive/negative 100 ppm sample-rate mismatch, longest application text, CRC rejection and capture gaps. Synthetic signals are not proof of over-the-air decoding. The existing 8 kHz FM audio tap is an experimental AM capture path: RF filtering, squelch, tone response, timing and CPU load require physical receive tests. Continuous single-frequency monitoring only; scanning, diversion of data bursts from the speaker, UTC logging and multi-block assembly are not implemented in this first version.

Protocol references (not source code):
- [Rohde & Schwarz, Manual of Transmission Methods, section 3.2 ACARS-VUHF](https://www.cryptomuseum.com/ref/files/RS_RefDoc_TransmissionMethods.pdf)
- [Stanford EE179, Lab 8, ACARS line coding and characters](https://web.stanford.edu/~pauly/ee179/Lab8.html)
- [Jaroslav Henner, The software-defined demodulator for ACARS, sections 4.2–4.3 (protocol and error protection)](https://fileserver-az.core.ac.uk/download/pdf/8981460.pdf)
- [Wavecom ACARS modulation and frequency summary](https://www.wavecom.ch/content/ext/MonitoringSystemOnlineHelp/worddocuments/acars.htm)
