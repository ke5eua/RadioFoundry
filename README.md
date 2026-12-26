# KE5EUA RadioFoundry

**Custom firmware and desktop CPS for Radioddity DB25-D / PRO and Baofeng DM-32UV.**

Maintained by Michael D. Hopwood Jr. (KE5EUA). This fork builds on [RadioFoundry](https://github.com/RadioFoundry/RadioFoundry), retains its original authorship and MIT firmware license, and adds the KE5EUA feature set. The CPS has its own GPL-3.0-or-later license and third-party notices.

[Releases](https://github.com/ke5eua/RadioFoundry/releases) · [Features](#firmware-feature-matrix) · [CPS](#desktop-cps-v0325) · [Building](#build-both-radios) · [User manual](docs/user/README.md)

**Release source:** [`ke5eua/repeater-acars-speaker`](https://github.com/ke5eua/RadioFoundry/tree/ke5eua/repeater-acars-speaker) · [December 25, 2026 release](https://github.com/ke5eua/RadioFoundry/releases/tag/ke5eua-2026.12.25). The firmware and CPS described below are from this feature branch, not the upstream-compatible `main` branch.

## Supported radios

| Target | Model | Display | Firmware image |
|---|---|---|---|
| `db25d` | Radioddity DB25-D / PRO | 160 × 128 color | Install BIN (includes BL2) |
| `dm32` | Baofeng DM-32UV | 240 × 320 color | Application BIN |

The DM-1701 is not an active KE5EUA release target. Other upstream board definitions are retained for upstream compatibility, not as supported products of this fork.

## Screenshots

These are actual firmware UI simulator renders from the KE5EUA green/logo build, not photographs of hardware.

| DB25-D / PRO | DM-32UV |
|---|---|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/refs/tags/ke5eua-2026.12.25/docs/ux/ke5eua/db25d-logo.png" width="240" alt="DB25-D KE5EUA startup logo"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/refs/tags/ke5eua-2026.12.25/docs/ux/ke5eua/dm32-logo.png" width="240" alt="DM-32UV KE5EUA startup logo"> |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/refs/tags/ke5eua-2026.12.25/docs/ux/ke5eua/db25d-green.png" width="240" alt="DB25-D Night Shift Green theme"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/refs/tags/ke5eua-2026.12.25/docs/ux/ke5eua/dm32-green.png" width="240" alt="DM-32UV Night Shift Green theme"> |

Both radios offer Dark (default), Light, High Contrast, Night (red) and Night Shift Green. Select **Settings > Display > Theme > Night Shift Green**. The original KE5EUA / WRJV225 artwork is embedded; factory bootloader status screens remain unchanged.

## Highlights

| Feature | DB25-D | DM-32UV |
|---|---|---|
| FM, DMR, P25 (including Phase 2), NXDN, YSF, D-STAR | Enabled | Enabled |
| APRS AFSK and DMR backend, RX and iGate | Enabled | Enabled |
| GPS, satellite tracking, nearby repeater database | Enabled | Enabled |
| Exclusive speaker selection | Enabled | Not enabled |
| AM airband receive, experimental ACARS receive, broadcast FM | Not enabled | Enabled |
| Split duplex hotspot | Disabled | Enabled |
| English user interface | Enabled | Enabled |
| Spanish and other translations | Disabled | Disabled |
| M17 | Not present in this source baseline | Not present in this source baseline |

D-STAR and experimental ACARS are compiled and host-tested; physical RF performance on these exact custom builds is not established. A compiled mode is not a guarantee of on-air interoperability. Non-amateur-band receive support does not authorize transmission outside permitted bands.

## Firmware feature matrix

The table lists every setting reported by `make BOARD=<target> print-config` for the default release builds. **On** = compiled in; **Off** = disabled or unsupported. Derived internal flags and any additional build-specific metadata are recorded in the release manifests.

| Build switch | DB25-D | DM-32UV |
|---|---|---|
| `USB_SERIAL_REQUEST` | Off | Off |
| `FM` | On | On |
| `SUBTONE` | On | On |
| `DMR` | On | On |
| `DMR_PRIVACY` | On | On |
| `DMR_AES` | On | On |
| `DMR_GPS` | On | On |
| `DMR_SMS` | On | On |
| `DMR_TMS` | On | On |
| `DMR_ARS` | On | On |
| `DMR_LRRP` | On | On |
| `DMR_EMERGENCY` | On | On |
| `DMR_ROAMING` | On | On |
| `DMR_TRUNK` | On | On |
| `DMR_TRUNK_TX` | On | On |
| `DMR_TRUNK_SUPL` | On | On |
| `DMR_TRUNK_GW` | On | On |
| `VOICE_CAPTURE` | Off | Off |
| `DMR_IP_GATEWAY` | On | On |
| `ZONE_SHARE` | On | On |
| `DMR_UDP_COMPRESS` | On | On |
| `NET_TCP` | On | On |
| `NET_KISS` | On | On |
| `NET_HTTP` | On | On |
| `NET_WEBCTL` | On | On |
| `NET_RIGCTL` | On | On |
| `NET_APRSIS` | On | On |
| `NET_USRP` | Off | Off |
| `MDNS` | On | On |
| `TFTP` | On | On |
| `TFTP_IDDB` | On | On |
| `IDDB_COMPACT` | On | On |
| `DMR_CONTROL_STATION` | On | On |
| `SNMP` | On | On |
| `SFR` | On | On |
| `TASK_STACKS` | On | On |
| `USB` | Off | Off |
| `HOSTLINK` | On | On |
| `USB_NETWORK` | Off | Off |
| `NET_PPP` | On | On |
| `HOTSPOT` | On | On |
| `HOTSPOT_SPLIT` | Off | On |
| `DEBUGLINK` | On | On |
| `DEBUGLINK_DMRIP` | Off | Off |
| `DEBUG_MEM` | On | On |
| `CPS_OPENFW` | On | On |
| `CPS_FAST` | On | On |
| `VFO` | On | On |
| `DIAG` | On | On |
| `BENCH_DIAG` | Off | Off |
| `FONT_XL` | Off | On |
| `FONT_AA` | Off | On |
| `FONT_BIG` | Off | On |
| `LANG_ES` | Off | Off |
| `LANG_IT` | Off | Off |
| `LANG_FR` | Off | Off |
| `LANG_PT` | Off | Off |
| `LANG_ZH` | Off | Off |
| `CJK_GLYPHS` | Off | Off |
| `LANG_DEFAULT_ES` | Off | Off |
| `LANG_DEFAULT_IT` | Off | Off |
| `LANG_DEFAULT_FR` | Off | Off |
| `LANG_DEFAULT_PT` | Off | Off |
| `LANG_DEFAULT_ZH` | Off | Off |
| `UI_COLOR` | On | On |
| `UI_SETTINGS` | On | On |
| `KE5EUA_GREEN` | On | On |
| `KE5EUA_SPLASH` | On | On |
| `SCAN` | On | On |
| `DUAL_WATCH` | On | On |
| `BEEP` | On | On |
| `SIG_TONES` | On | On |
| `FM_TX_TONES` | On | On |
| `DTMF` | On | On |
| `RX_EXT` | On | On |
| `VOX` | Off | Off |
| `REF_TRIM` | On | On |
| `SPEAKER_SELECT` | On | Off |
| `VIBRATE` | Off | Off |
| `BT` | Off | Off |
| `BT_AUDIO` | Off | Off |
| `BT_HOSTLINK` | Off | Off |
| `FOTA` | Off | Off |
| `FOTA_UNSIGNED` | Off | Off |
| `BT01` | Off | Off |
| `GPS` | On | On |
| `STUB_ENTRY` | On | On |
| `NAND_STORAGE` | On | Off |
| `CRASH_LOG` | On | On |
| `CRASH_SCREEN` | On | On |
| `SUPPORT_INFO` | On | On |
| `FAULT_TRACE` | On | On |
| `AM_RX` | Off | On |
| `BCAST_FM` | Off | On |
| `APRS` | On | On |
| `APRS_AFSK` | On | On |
| `APRS_RX` | On | On |
| `APRS_IGATE` | On | On |
| `GPS_SKY` | On | On |
| `SATELLITE_TLE` | On | On |
| `REPEATER_LIST` | On | On |
| `ACARS` | Off | On |
| `KEY_ASSIGN` | On | On |
| `CHANNEL_LIST` | On | On |
| `CHANNEL_EDIT` | On | On |
| `ZONE_EDIT` | On | On |
| `CONTACT_EDIT` | On | On |
| `P25` | On | On |
| `P25_TRUNK` | On | On |
| `P25_PHASE2` | On | On |
| `NXDN` | On | On |
| `NXDN_SCRAMBLER` | On | On |
| `YSF` | On | On |
| `DSTAR` | On | On |
| `AIR_RX_ADAPT` | On | On |

## Desktop CPS v0.3.25

The KE5EUA RadioFoundry CPS supports both models through their programming cable and detects firmware/model capabilities before writing. It provides channel, zone and contact editing, codeplug backup/restore, presets, CSV import, nearby repeater and satellite profile management, feature-aware modes, and compatible firmware update/recovery. Live Settings uses the radio's native menu over its debug link to adjust supported settings; it is not an offline editor of every internal variable.

- Ubuntu/Debian: `sudo apt install ./ke5eua-radiofoundry-cps_0.3.25_all.deb`
- RPM-based Linux: install the RPM with the distribution's dependency-resolving package manager (see release notes).
- Windows x64: extract the portable ZIP and start the included launcher.

The CPS and firmware should be downloaded from the same KE5EUA release. Verify the published SHA-256 sums. Back up the radio and keep the appropriate stock codec. Never flash a binary for the other model. The proprietary codec is **not included**.

## Build both radios

Requires C-SKY GCC 15.2.0, Python and GNU Make, plus initialized submodules. See [toolchain setup](docs/dev/building.md).

```sh
git clone --branch ke5eua/repeater-acars-speaker https://github.com/ke5eua/RadioFoundry.git
cd RadioFoundry
git submodule update --init --recursive
make BOARD=db25d -j4 all stack-check
make BOARD=dm32 -j4 all stack-check
make -C tests/host run-dstar run-radiofoundry-port
```

The release contains matched BIN and JSON manifests for each radio, application sizes and checksums, plus CPS packages and source. Hardware testing has not been performed on the specific KE5EUA release images. Firmware is provided under [MIT](LICENSE); see [AUTHORS](AUTHORS), [CONTRIBUTORS](CONTRIBUTORS) and [LICENSES](LICENSES).

---

## Upstream reference (not KE5EUA release scope)

The following RadioFoundry registry and documentation describe the wider upstream project, including boards this fork does not release. Retained to preserve upstream documentation and generated registry checks.

## Radios and status

<!-- generated: tools/boards.py docs radios; edit boards/*/board.toml [status] and docs/spec/radios.md -->
| Radio | Builds | Host tests | On the radio | Support |
|---|:---:|:---:|:---:|---|
| [Baofeng DM-32UV](docs/testing/dm32-bringup.md) | ● | ● | ● | FM and DMR voice both ways, CTCSS/DCS, APRS both ways, GPS, the hotspot and each split duplex half work on air. Open: both slots through a duplex hotspot. |
| [Baofeng DM-1701](docs/spec/hardware-dm1701.md), Retevis RT84 | ● | ● | ● | FM, DMR voice and data, text messages, alerts, emergency, scan, the hotspot, single frequency repeating, each split duplex half and the USB network services work on air. Open: standalone SFR and a two-radio split duplex pair. |
| [Baofeng DM-1801 Pro](docs/testing/dm1801pro-bringup.md) | ● | ● | ● | FM with CTCSS/DCS, DMR voice with the radio's own codec, DMR data and text, the hotspot, single frequency repeating, the PPP network services and each split duplex half work on air. Open: VHF transmit and VOX. |
| [Radioddity DB25-D PRO](docs/spec/hardware-db25d.md), Kydera CDR-300UV (mobile) | ● | ● | ● | FM and DMR voice both ways, the hotspot, the DMR VFO, the PPP network services, cable programming and settings storage work on the radio. The older FD6818 batches run the same image, untested on a radio. Open: the Retevis RT73. |
| [TYT MD-380](docs/testing/md380-bringup.md), MD-390, Retevis RT3 | ● | ● | ● | FM with CTCSS both ways, DMR voice and SMS in simplex and through a repeater or hotspot on either slot, P25 (conventional and trunked), NXDN and YSF voice, and codeplug and ID database programming work on a UHF radio. Open: DCS, the tone deviation and the untested VHF image. |
| [TYT MD-UV380](docs/testing/mduv380-bringup.md), MD-UV390, Retevis RT3S, MD-UV390 Plus 5 W, MD-UV390 Plus 10 W | ● | ● | ● | Built on the UV380 family code, with the MD-UV380's keys, display, power tables and GPS. Run on radios by community testers. |
| [TYT MD-9600](docs/spec/hardware-md9600.md), Retevis RT90 (mobile) | ● | ● | ● | One image serves every board revision. On a V1-V3 radio, FM and DMR on both bands, DMR voice and data, text messages, roaming, scan, dual watch, APRS, the hotspot, each split duplex half and the USB network services work on air, with every power level measured on both bands. V4A/V5 boards are detected; on older boards the radio asks for the revision once. Open: V4 boards have not run on a radio, one V4A/V5 report has DMR transmit dropping out (#750), and SFR loses inbound voice frames. |
| Radioddity GD-88, Kydera DR-880UV | ● | ● | ◐ | Broadcast FM receive, analog FM, DMR voice and data, P25 Phase 1+2 and NXDN voice, dual watch on the second receiver, transmit, saved settings and the host link work on the radio. Open: a wattmeter check of the power levels. |
| AnyTone AT-D578UV, AT-D578UV PRO, AT-D578UV PLUS (mobile) | ● | ● | ◐ | FM, DMR voice, text messages and positions, P25 and NXDN voice, dual watch, GPS and the flash stub work on the GD32F303 radios. Open: air band AM on a radio with the KTMicro receiver. The AT32 radios take the d578uva beta build. |
| [Retevis RT10](docs/spec/hardware-rt10.md) | ● | ● | ● | Boots from the boot ROM with the host link, stub entry, the watchdog and the crash log. FM receive with CTCSS/DCS decode, FM transmit, DMR transmit and receive with the radio's own codec, P25 (conventional, and trunked transmit) and NXDN at 4800 bit/s on stored channels, and APRS transmit work on the radio. |
| [Baofeng DM-36](docs/spec/hardware-dm36.md), DM36UV, DM36PRO, DM36 PLUS, DM36Ultra, MD36UV, AT36D, GT36D | ● | ● | ◐ | Boot and debug link verified over the programming cable. Two-way FM and DMR voice checks are pending on this build. |
| AnyTone AT-D878UV, AT-D878UV Plus, AT-D878UVII Plus, AT-D868UV v2b (96 KB RAM) | ◐ | ◐ | ◐ | In progress ([#391](https://github.com/radiofoundry/radiofoundry/pull/391)). FM, DMR, GPS, APRS, display, keys, settings, codeplug, USB programming and beeps work on the AT-D878UV; AT-D868UV v2b is untested. Open: Bluetooth. |
| Radioddity GD-77 / GD-77S, TYT MD-760, Baofeng DM-1801 (2018-2021) / DM-860, RD-5R | ◐ | ◐ | ◐ | In progress ([#181](https://github.com/radiofoundry/radiofoundry/pull/181)). 128x64 UI, keys, power, FM receive and DMR data work. Open: transmit, codec and update path on a radio (the DM-1801 v2 / DR-1801UV and the DM-1801 Pro are different hardware). |
| AnyTone AT-D890UV, BTECH DA-7X2 / DA-7X2 PRO, BridgeCom Maverick / Maverick Pro | ◐ | ◐ | ◐ | In progress ([#2009](https://github.com/radiofoundry/radiofoundry/pull/2009)). Partly tested on a radio. DA-7X2 (#639) and Maverick (#871) are the same radio. |
| AnyTone AT-D168UV / AT-D168UV PRO, Radioddity GD-168 / GD-168 PRO | ◐ | ◐ | ◐ | In progress ([#2129](https://github.com/radiofoundry/radiofoundry/pull/2129)). Partly tested on a radio. GD-168 (#743) is the same radio. |
| TYT MD-2017 / Retevis RT82 | ◐ | ◐ | ○ | In progress ([#297](https://github.com/radiofoundry/radiofoundry/pull/297)). Builds on the UV380 family with the MD-2017's pins, keys, navigation ring and second AT1846S; second receiver rests. Open: every function on air. |
| Radioddity DB40-D, Kydera CDR-700UV (mobile) | ○ | ○ | ○ | Planned. Hardware needed. Dual HR_C7000-class SoCs (A and B); follows the GD-88 port. |
| AnyTone AT-D868UV (64 KB RAM) | ○ | ○ | ○ | Planned. Follows the AT-D878UV port; needs a build that fits 64 KB RAM. |
| BTECH DMR-6X2 / DMR-6X2 PRO, Alinco DJ-MD5, Radioddity GD-AT10G | ○ | ○ | ○ | Planned. Follows the AT-D878UV port. |
<!-- end generated -->

● done&nbsp;&nbsp; ◐ partly, or only in the linked pull request so far&nbsp;&nbsp; ○ not yet

- **Releases** carry firmware for the supported radios (without the codec), `rfoundry` for Windows, macOS and Linux,
  and the user manual as a PDF. Nothing to build: install with the [web installer](https://radiofoundry.org/flash/index.html), or see [Installing](docs/user/02-installing.md).
- **What has been checked on the air**, per feature and per radio: [on-air coverage](docs/testing/on-air-coverage.md)
  and the [feature matrix](docs/feature-matrix.md#checked-on-each-radio). "Host-tested" means it works against
  simulated chips, not yet on air.
- **Check TX frequency** against an external reference (counter, service monitor or MMDVMCal) before relying on it:
  accuracy comes from each radio's factory calibration, and one MD-380 measured 1.9 kHz high
  ([#108](https://github.com/radiofoundry/radiofoundry/issues/108)).
- The chips in each radio and the planned port order: [docs/spec/radios.md](docs/spec/radios.md).

## Features

| Feature | What it does |
|---|---|
| **DMR voice** | Group and private calls, talker alias, basic privacy ([dmr-voice](docs/spec/dmr-voice.md)) |
| **DMR data** | Text messages, wireless zone & channel sharing, ARS, LRRP, call alert, radio check ([dmr-data](docs/spec/dmr-data.md), [zone-share](docs/spec/zone-share.md)) |
| **Emergency** | Alarm, emergency call with hot mic, alerts ([dmr-emergency](docs/spec/dmr-emergency.md)) |
| **FM** | CTCSS/DCS, roger beep, 1750 Hz burst ([radio-features](docs/spec/radio-features.md)) |
| **Dual watch, scan, VFO** | Two channels at once; zone, VFO and dual watch scan that stops for DMR calls in progress; any frequency by hand in FM or DMR ([radio-features](docs/spec/radio-features.md)) |
| **Roaming** | Moves to the strongest repeater of a zone, surveying sites during idle beacons ([dmr-roaming](docs/spec/dmr-roaming.md)) |
| **APRS** | Position, status and messages on FM, positions over DMR to an APRS gateway, KISS TNC ([aprs](docs/spec/aprs.md)) |
| **Hotspot** | The radio is an MMDVM modem over USB, including MMDVM single frequency repeating ([mmdvm-protocol](docs/spec/mmdvm-protocol.md), [sfr](docs/spec/sfr.md)) |
| **USB network** | The radio is a USB network adapter that routes IP over DMR, with a status page, rigctld, KISS over TCP, APRS-IS, mDNS, TFTP and SNMP on the link ([usb-network](docs/spec/usb-network.md), [tcp-services](docs/spec/tcp-services.md)) |
| **Split duplex repeater** | Experimental: two radios on one MMDVM host as a full duplex repeater ([split-duplex](docs/spec/split-duplex.md)) |
| **Programming** | The Codeplug Editor on the web site, or qdmr ([cps-protocol](docs/spec/cps-protocol.md)) |
| **UI** | Designed from first principles, the same on a 128x64 mono LCD or a 240x320 color panel, keypad or knob, with press budgets checked by the host tests ([principles](docs/ux/principles.md), [screens](docs/ux/screens/)) |

What each radio supports is in the [feature matrix](docs/feature-matrix.md). Every feature that costs flash has a
build switch ([build-config](docs/build-config.md)).

## Interoperability

**Across hardware.** One core runs on every radio, and never checks which radio it's on. A board file picks the chips
and describes the bands, power levels, screen and keys. Today that's two MCUs (STM32F405, C-SKY CK803S), three DMR
modems (HR_C5000, HR_C6000, HR_C7000) and four RF chips (AT1846S, BK4819, FD6818, SKY72310) under the same code.

**With the radios and software people already have.** We support the formats other radios use:

| Area | Supported now | Planned |
|---|---|---|
| Air interface | ETSI DMR Tier II: simplex, repeater, MMDVM SFR (single frequency repeater), repeater roaming; ETSI DMR Tier III trunking, radio side ([few radio checks recorded](docs/feature-matrix.md#checked-on-each-radio)) | Standalone SFR (repeater and user roles on a channel) |
| Text messages | ETSI IP text (the default; individual texts confirmed); Motorola TMS; ETSI short data in 7-bit, ISO 8859, UTF-8 and UTF-16; ETSI UDT text | Hytera text format |
| Location | Motorola LRRP location answers and ARS registration; ETSI GPS Info in voice calls (the caller's position shown with distance and bearing, ours sent from the APRS position); APRS position, status and messages on FM (Bell 202 AFSK) and positions over DMR to an APRS gateway ID; KISS TNC on USB | NMEA from the radio's GPS receiver, ETSI UDT location reports, APRS receive and iGate on radios that can sample received audio |
| Signaling | call alert, radio check and emergency, each in the Motorola and ETSI forms; talker alias in all four ETSI formats | DTMF and 5-tone on FM |
| Privacy and encryption | Motorola Basic Privacy, Anytone 16-bit Basic Privacy; AES-256 voice per the DMR Association interoperability profile ([no radio checks recorded yet](docs/feature-matrix.md#checked-on-each-radio); on most radios, only RadioFoundry radios can decode what is sent) | ARC4 per the DMR Association interoperability profile; AES-256 voice that every radio can send to other makes |
| Programming | The Codeplug Editor on the web site: every RadioFoundry radio over USB or the programming cable, CSV and qdmr YAML import and export, DMR ID database and contacts from RadioID.net. qdmr, over its open-firmware codeplug protocol | an open, published native codeplug format with its own qdmr driver |
| Hotspot and network | MMDVM modem protocol (MMDVMHost, Pi-Star, WPSD and the networks behind them); IP over DMR with the radio as a USB network adapter (confirmed data, SAP 3 compressed UDP headers, control station mode for dispatch software); HTTP status, Hamlib rigctld, KISS over TCP, APRS-IS, mDNS, TFTP and SNMPv2c on the USB link; two radios as one full duplex repeater (experimental, build switch; each half passes on air, one pair checked on the bench) | the split duplex host side (`tools/split_duplex_host.py` is a test host) |
| Audio to a computer | | USRP over UDP (AllStarLink, DVSwitch), USB sound card with serial-line PTT ([usb-audio](docs/spec/usb-audio.md)) |

"Supported now" means built and passing its tests; [Radios and status](#radios-and-status) says what is checked on air.
Every format is specified in [docs/spec](docs/spec), so other projects can implement the same thing.

## The AMBE codec

DMR voice needs DVSI's proprietary AMBE+2 vocoder. RadioFoundry never ships it, in this repository or in any binary.

Each radio runs the codec from its own stock firmware. [rfoundry](tools/rfoundry/README.md) takes it from the stock
firmware file you downloaded, on your machine, checks that file by SHA-256 and writes the codec with RadioFoundry. If the radio
already holds the right codec, it writes only RadioFoundry's own sectors. Without a codec the firmware runs FM only. Details
and supported stock files: [the codec](docs/dev/codec.md).

## Building

You need make, Python 3.11 or later, and `arm-none-eabi-gcc` (STM32F405 radios) or a `csky-elf` GCC (HR_C7000
radios).

```
tools/boards.py list        # the board ids
make BOARD=dm1701           # one board's image; there is no default board
make -C tests/host          # host tests
tools/ci.sh                 # everything a pull request must pass
```

Toolchains, make targets and each radio's flashing route: [building](docs/dev/building.md).

## Documentation

| | |
|---|---|
| [User manual](docs/user/README.md) | Installing, keys and screens, FM, DMR, messages, hotspot, settings, troubleshooting (also a PDF in each release) |
| [Developer docs](docs/dev/README.md) | Architecture, building, adding a radio, testing, the debug link, CPS, the codec, contributing, releases |
| [Specs](docs/spec/README.md), [UX](docs/ux/), [Testing](docs/testing/README.md) | Behavior, hardware and protocols; UI design; test procedures. Everything: [docs/README.md](docs/README.md) |

## How it's tested

| Level | What it does |
|---|---|
| Unit | Single pieces (error correction, encoders, the settings format) against answers from the standards or real radios |
| Software in the loop | The real firmware code, built for the host, runs whole features (calls, messages, codeplug writes) against simulated chips |
| UI simulator | Draws the real screens at every display size, walks the menus with scripted keys, and renders every screenshot here |
| Hardware in the loop | The same kind of scripts against a radio on USB over the [debug link](docs/spec/debuglink.md), with an SDR bench as the other station ([tests/hil](tests/hil/README.md)) |

`tools/ci.sh` builds every radio with each feature switch on and off, checks that every image fits, and runs the
license and clean-room checks. CI runs the host tests (also under ASan and UBSan) and every default build on each
push, and the full matrix nightly ([CI](docs/dev/ci.md), [testing](docs/dev/testing.md)).

## FAQ

**Why allow commercial use?**

Why not? Commercial use is the reason we can buy $40 DMR radios. If everything DMR were ham-only, we would still be
paying $500 for a decent radio. Nobody "loses" here, because the project authors aren't trying to make any money off
of this. If someone can figure out a way to use it in their product and make money, great! We're not in the business
of selling DMR firmware, we just want everyone to have access to a decent one.

**Why reinvent the wheel?**

RadioFoundry covers most of these radios with one core under a license that lets anyone use it, so work on one radio
helps every other.

**Why another radio firmware?**

DMR has features that cheaper radios almost never implement: data, location, emergency, roaming, IP. They are
useful in commercial service and to hams alike.

**How can I help?**

Any way you can:

- **Test and report.** Run RadioFoundry on your radio and [report what breaks](https://github.com/radiofoundry/radiofoundry/issues/new?template=bug_report.yml). If the radio restarted,
  include the crash log from **Settings > Advanced > Crash log** ([settings](docs/user/17-settings.md#crash-log)).
- **Ask.** [Request a feature](https://github.com/radiofoundry/radiofoundry/issues/new?template=feature_request.yml) or [a radio](https://github.com/radiofoundry/radiofoundry/issues/new?template=radio_request.yml) you'd like supported.
- **Contribute.** Send pull requests for code or docs ([contributing](docs/dev/contributing.md)).
- **Donate or lend a radio.** This helps the most, especially older models that are hard to find now, because every
  port needs the hardware on the bench.

**Can I use RadioFoundry in my own project?**

Yes, including commercial and closed-source products. The license has one condition: keep our copyright and
license notices in the code you copy and with the firmware you ship. We also ask that you give your project its
own name. If you're adding a feature, we'd be glad to have it here, credited to you, on every radio whose
hardware can run it: start a [discussion](https://github.com/radiofoundry/radiofoundry/discussions) or send a pull
request. Details: [using RadioFoundry in your project](FORKING.md).

**Was this project AI-generated?**

No. This project is the result of thousands of hours of combined human effort from several contributors, spent on
radio teardowns, reverse engineering, software architecture, and testing. AI was used as a pair programmer to speed up
support for additional radios and to make the project's ambitious scope possible and sustainable.

## Clean room and licensing

RadioFoundry is MIT licensed ([LICENSE](LICENSE)) and a clean-room project: code is written from prose specs, datasheets and
public standards, independent of earlier radio firmwares. No GPL code, no non-commercial code, no vendor SDKs. The
rules and checks: [docs/CLEANROOM.md](docs/CLEANROOM.md). Third-party code in `third_party/` (FreeRTOS, TinyUSB, ST's
HAL and CMSIS) keeps its own permissive license ([LICENSES/](LICENSES/)). So do the few files in the tree ported from
permissively licensed code, each under its original notice: the full-rate voice decoder's dequantizer and tables come
from mbelib (ISC). One file is under a stricter license: the SCT3258 boot block
([drivers/modem/sct/sct3258_boot.c](drivers/modem/sct/sct3258_boot.c), BSD-3-Clause-Attribution): every copy, source
or binary, carries its notice and acknowledgment. To build on RadioFoundry in
another project: [using RadioFoundry in your project](FORKING.md).

## Acknowledgements

RadioFoundry builds on years of community work that opened these radios up. None of that code is in RadioFoundry (see above), but
the reverse engineering and documentation behind it made this project possible. Thanks to:

- Travis Goodspeed KK4VCZ and the md380tools contributors, for the first open work on the MD-380 family.
- Warren Merkel KD4Z, for md380tools-vm and for support of the open DMR software development community.
- Roger Clark VK3KYY, Kai Ludwig DG4KLU, Daniel Caujolle-Bert F1RMB and the OpenGD77 contributors, for open
  firmware on the GD-77, MD-UV380, DM-1701, MD-9600 and others.
- The OpenRTX team, for their hardware documentation.
- The OpenDM32 project, for its DM-32UV research.
- Jonathan Naylor G4KLX and the MMDVM and MMDVMHost contributors, for open hotspots and repeaters.
- Cort Buffington N0MJS and the HBlink contributors, for open DMR networking.
- Hannes Matuschek DM3MAT and the qdmr contributors, for qdmr, which RadioFoundry radios work with.

And to the author of mbelib, whose ISC-licensed decoder the full-rate voice decoder's dequantizer is ported from.

## Contributing

Issues and pull requests are welcome. Read [docs/CLEANROOM.md](docs/CLEANROOM.md) first, keep radio-specific code out
of `core/`, put anything that costs flash behind a `CONFIG_` switch, and make sure `tools/ci.sh` passes. Details:
[contributing](docs/dev/contributing.md). Building something on RadioFoundry in your own project? Read
[FORKING.md](FORKING.md): what the license asks, and why we'd rather have your feature here.

## Layout

| Path | What |
|---|---|
| `core/` | Radio-independent code: DMR stack (`core/dmr`), radio state machine (`core/radio`), UI (`core/ui`), hotspot, host link, codeplug, settings, CPS, debug link |
| `hal/` | Interfaces the core uses (modem, RF, audio, codec, flash, display, input), and the `board_t` descriptor |
| `drivers/` | Chip drivers shared across radios |
| `platform/` | Per-SoC startup, clocks, interrupts and RTOS glue (`stm32f4`, `hrc7000`) |
| `boards/` | One directory per radio: board descriptor, pins, feature defaults, linker script, codec hosting |
| `boot/` | BL2s in front of the application, for radios whose loader starts it directly (`boot/db25d`, `boot/gd88`, `boot/gd88b`; the common part in `boot/hrc7000`) |
| `config/` | Build-time feature switches |
| `third_party/` | Permissively licensed upstream code, as submodules (FreeRTOS, ST HAL and CMSIS, TinyUSB) |
| `tools/` | Flashing (`rfoundry`), release packaging, codec merge, CPS client, debug link client (`rfoundry_debug.py`), CI, SDR bench tools |
| `tests/host/` | Unit and SIL tests, the UI simulator (`tests/host/sim`) |
| `tests/hil/` | HIL tests: pytest against a radio and the SDR bench |
| `docs/spec/` | Behavior, hardware facts and protocols; `gotchas.md` indexes past bugs, one page per subsystem in `gotchas/` |
| `docs/ux/` | UI principles, flows, the screenshot gallery |
| `docs/user/`, `docs/dev/`, `docs/testing/` | User manual (built to PDF on release tags), developer documentation, test procedures |
