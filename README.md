# KE5EUA RadioFoundry

**Custom firmware and desktop CPS for Radioddity DB25-D / PRO and Baofeng DM-32UV.**

Maintained by Michael D. Hopwood Jr. (KE5EUA). This fork builds on [RadioFoundry](https://github.com/RadioFoundry/RadioFoundry), retains its original authorship and MIT firmware license, and adds the KE5EUA feature set. The CPS has its own GPL-3.0-or-later license and third-party notices.

[Releases](https://github.com/ke5eua/RadioFoundry/releases) · [Features](#firmware-feature-matrix) · [CPS](#desktop-cps-v0412) · [Building](#build-both-radios) · [User manual](docs/user/README.md)

**Development branch:** [`ke5eua/repeater-acars-speaker`](https://github.com/ke5eua/RadioFoundry/tree/ke5eua/repeater-acars-speaker) · [December 28, 2026 release](https://github.com/ke5eua/RadioFoundry/releases/tag/ke5eua-2026.12.28-cps-0.4.12). The firmware and CPS described below are from this feature branch, not the upstream-compatible `main` branch.

## Source and release status

| Channel | Revision | Status |
|---|---|---|
| Published firmware and CPS | `6f3eb19b` / CPS v0.4.12 | Downloadable release; use the matching BIN and JSON |
| Synced custom source | [`00562881`](https://github.com/ke5eua/RadioFoundry/commit/0056288190203819e599ac73bb657506d4abbb28) | Includes upstream through `eca1b721`; both firmware targets built from the identical source tree at `25239cfc` |
| Fork main | [`f2c6a4d7`](https://github.com/ke5eua/RadioFoundry/commit/f2c6a4d7ed2a12c5b005943aeadad4797ccdf489) | Upstream-compatible branch; custom feature work remains separate |

The December 28 source sync incorporates upstream DMR trunking and slot terminator fixes. Both custom targets retain
the exact 117 resolved release switches. The newly synced binaries have not replaced the downloadable release;
CPS v0.4.12 is validated against the published revision, not every future firmware revision.

## MDC-1200 and POCSAG release — December 28, 2026

- **Firmware revision:** [`6f3eb19b`](https://github.com/ke5eua/RadioFoundry/commit/6f3eb19b0f4148bb2416dde05484d456b9d272d9) for both radios.
- **Desktop CPS:** v0.4.12, with matching offline native settings and firmware manifest validation.
- **Release tag:** `ke5eua-2026.12.28-cps-0.4.12`. The tag pins the compiled firmware source, independently of this documentation update.
- Adds experimental MDC-1200 FM PTT ID encoding/decoding and receive-only POCSAG paging. All prior resolved firmware switches are preserved, with only these two added.

| Download | Format |
|---|---|
| [DB25-D + DM-32UV firmware](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/KE5EUA-RadioFoundry-MDC-POCSAG-6f3eb19b-Firmware.zip) | ZIP: both BINs, matching JSON, resolved configurations, source patch, test report and checksums |
| DB25-D / PRO firmware | [Install BIN](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/rfoundry-db25d-ke5eua-mdc-pocsag-6f3eb19b.bin) · [Matching JSON](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/rfoundry-db25d-ke5eua-mdc-pocsag-6f3eb19b.json) |
| DM-32UV firmware | [Application BIN](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/rfoundry-dm32-ke5eua-mdc-pocsag-6f3eb19b.bin) · [Matching JSON](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/rfoundry-dm32-ke5eua-mdc-pocsag-6f3eb19b.json) |
| [Linux x86_64 CPS](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/KE5EUA-RadioFoundry-CPS-v0.4.12-x86_64.AppImage) | AppImage |
| [Ubuntu / Zorin / Debian CPS](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/ke5eua-radiofoundry-cps_0.4.12_all.deb) | DEB |
| [CPS source](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/KE5EUA-RadioFoundry-CPS-v0.4.12-Source.zip) | ZIP |
| [Fedora / RPM Linux CPS](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/ke5eua-radiofoundry-cps-0.4.12-1.noarch.rpm) | RPM (noarch) |
| [Windows x64 CPS](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/KE5EUA-RadioFoundry-CPS-v0.4.12-Windows-x64.zip) | Portable ZIP |
| [All-assets SHA-256 checksums](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/KE5EUA-RadioFoundry-6f3eb19b-CPS-0.4.12-SHA256SUMS-all-assets.txt) | TXT |

Windows x64 portable and RPM packages have been added to the existing v0.4.12 release. Individual BIN and JSON files are also available for both models, identical to the firmware ZIP contents. The all-assets checksum file covers all six build packages and the four individual firmware files; earlier checksum files remain available. Use the matching CPS for the new native settings.

## Supported radios

| Target | Model | Display | Firmware image |
|---|---|---|---|
| `db25d` | Radioddity DB25-D / PRO | 160 × 128 color | Install BIN (includes BL2) |
| `dm32` | Baofeng DM-32UV | 240 × 320 color | Application BIN |

The DM-1701 remains a CPS USB DFU flash-only target; no DM-1701 firmware is built or distributed. Other upstream board definitions are retained for upstream compatibility, not as supported products of this fork.

## Screenshots

[Radio interface](#radio-interface-gallery) · [Custom features](#firmware-feature-gallery) · [Desktop CPS](#desktop-cps-v0412) · [Full screenshot archive](#full-screenshot-archive)

These are actual firmware UI simulator renders from the KE5EUA green/logo build, not photographs of hardware.

| DB25-D / PRO | DM-32UV |
|---|---|
| <img src="docs/ux/ke5eua/db25d-logo.png" width="240" alt="DB25-D KE5EUA startup logo"> | <img src="docs/ux/ke5eua/dm32-logo.png" width="240" alt="DM-32UV KE5EUA startup logo"> |
| <img src="docs/ux/ke5eua/db25d-green.png" width="240" alt="DB25-D Night Shift Green theme"> | <img src="docs/ux/ke5eua/dm32-green.png" width="240" alt="DM-32UV Night Shift Green theme"> |

Both radios offer Dark (default), Light, High Contrast, Night (red) and Night Shift Green. Select **Settings > Display > Theme > Night Shift Green**. The original KE5EUA / WRJV225 artwork is embedded; factory bootloader status screens remain unchanged. Outside the single-color night themes, eight accent colors are available: Default, Red, Orange, Yellow, Teal, Light blue, Purple and Pink.

### Radio interface gallery

Representative upstream UI simulator captures at the two supported display sizes. These illustrate the shared interface
and may use a different simulator configuration from the KE5EUA release. They are not additional claims of enabled
features or hardware testing. See the exact build matrix below.

| Screen | DB25-D display size | DM-32UV display size |
|---|---|---|
| FM VFO | <img src="docs/ux/screens/160x128/home_vfo.png" width="240" alt="160 by 128 FM VFO simulator screen"> | <img src="docs/ux/screens/240x320/home_vfo.png" width="180" alt="240 by 320 FM VFO simulator screen"> |
| DMR home / last heard | <img src="docs/ux/screens/160x128/home_dmr_lastheard.png" width="240" alt="160 by 128 DMR home / last heard simulator screen"> | <img src="docs/ux/screens/240x320/home_dmr_lastheard.png" width="180" alt="240 by 320 DMR home / last heard simulator screen"> |
| Dual watch | <img src="docs/ux/screens/160x128/home_dual.png" width="240" alt="160 by 128 Dual watch simulator screen"> | <img src="docs/ux/screens/240x320/home_dual.png" width="180" alt="240 by 320 Dual watch simulator screen"> |
| Channel list | <img src="docs/ux/screens/160x128/channels.png" width="240" alt="160 by 128 Channel list simulator screen"> | <img src="docs/ux/screens/240x320/channels.png" width="180" alt="240 by 320 Channel list simulator screen"> |
| Channel editor | <img src="docs/ux/screens/160x128/channel.png" width="240" alt="160 by 128 Channel editor simulator screen"> | <img src="docs/ux/screens/240x320/channel.png" width="180" alt="240 by 320 Channel editor simulator screen"> |
| Zones | <img src="docs/ux/screens/160x128/zones.png" width="240" alt="160 by 128 Zones simulator screen"> | <img src="docs/ux/screens/240x320/zones.png" width="180" alt="240 by 320 Zones simulator screen"> |
| Contacts | <img src="docs/ux/screens/160x128/contacts.png" width="240" alt="160 by 128 Contacts simulator screen"> | <img src="docs/ux/screens/240x320/contacts.png" width="180" alt="240 by 320 Contacts simulator screen"> |
| DMR messaging | <img src="docs/ux/screens/160x128/messages.png" width="240" alt="160 by 128 DMR messaging simulator screen"> | <img src="docs/ux/screens/240x320/messages.png" width="180" alt="240 by 320 DMR messaging simulator screen"> |
| GPS sky view | <img src="docs/ux/screens/160x128/gps_sky.png" width="240" alt="160 by 128 GPS sky view simulator screen"> | <img src="docs/ux/screens/240x320/gps_sky.png" width="180" alt="240 by 320 GPS sky view simulator screen"> |
| APRS station details | <img src="docs/ux/screens/160x128/aprs_station.png" width="240" alt="160 by 128 APRS station details simulator screen"> | <img src="docs/ux/screens/240x320/aprs_station.png" width="180" alt="240 by 320 APRS station details simulator screen"> |
| Satellite pass prediction | <img src="docs/ux/screens/160x128/satellite_passes.png" width="240" alt="160 by 128 Satellite pass prediction simulator screen"> | <img src="docs/ux/screens/240x320/satellite_passes.png" width="180" alt="240 by 320 Satellite pass prediction simulator screen"> |
| Scan actions | <img src="docs/ux/screens/160x128/scan_actions.png" width="240" alt="160 by 128 Scan actions simulator screen"> | <img src="docs/ux/screens/240x320/scan_actions.png" width="180" alt="240 by 320 Scan actions simulator screen"> |
| Hotspot | <img src="docs/ux/screens/160x128/hotspot.png" width="240" alt="160 by 128 Hotspot simulator screen"> | <img src="docs/ux/screens/240x320/hotspot.png" width="180" alt="240 by 320 Hotspot simulator screen"> |
| Sound settings | <img src="docs/ux/screens/160x128/settings_sound.png" width="240" alt="160 by 128 Sound settings simulator screen"> | <img src="docs/ux/screens/240x320/settings_sound.png" width="180" alt="240 by 320 Sound settings simulator screen"> |
| Light theme | <img src="docs/ux/screens/160x128/home_dmr__light.png" width="240" alt="160 by 128 Light theme simulator screen"> | <img src="docs/ux/screens/240x320/home_dmr__light.png" width="180" alt="240 by 320 Light theme simulator screen"> |
| High contrast theme | <img src="docs/ux/screens/160x128/home_dmr__high_contrast.png" width="240" alt="160 by 128 High contrast theme simulator screen"> | <img src="docs/ux/screens/240x320/home_dmr__high_contrast.png" width="180" alt="240 by 320 High contrast theme simulator screen"> |
| Night red theme | <img src="docs/ux/screens/160x128/home_dmr__night.png" width="240" alt="160 by 128 Night red theme simulator screen"> | <img src="docs/ux/screens/240x320/home_dmr__night.png" width="180" alt="240 by 320 Night red theme simulator screen"> |
| Light blue accent | <img src="docs/ux/screens/160x128/home_dmr__light_blue.png" width="240" alt="160 by 128 Light blue accent simulator screen"> | <img src="docs/ux/screens/240x320/home_dmr__light_blue.png" width="180" alt="240 by 320 Light blue accent simulator screen"> |

### Firmware feature gallery

The following captures are rendered by the native firmware UI simulator using the released source revision `d93cde0d` and synthetic radio data. They demonstrate the menus and display behavior, not physical RF reception, satellite availability, or on-air interoperability. The geometry for DB25-D is 160 × 128 and for DM-32UV is 240 × 320. Only the features listed for the respective radio in the feature matrix are supported by its release build.

**Nearby repeaters and measurement units**

| DB25-D — HAM repeaters (metric) | DB25-D — HAM repeaters (US customary) |
|---|---|
| <img src="docs/ux/ke5eua/firmware-d93cde0d/db25d-repeater-list.png" width="320" alt="DB25-D HAM repeaters with range in kilometers"> | <img src="docs/ux/ke5eua/firmware-d93cde0d/db25d-repeater-list-us.png" width="320" alt="DB25-D HAM repeaters with range in miles"> |

| DB25-D — GMRS repeater details | DM-32UV — GMRS repeater details |
|---|---|
| <img src="docs/ux/ke5eua/firmware-d93cde0d/db25d-gmrs-detail.png" width="320" alt="DB25-D GMRS repeater details and Try action"> | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-gmrs-detail-us.png" width="240" alt="DM-32UV GMRS repeater with plus 5 MHz offset and distance in miles"> |

| DB25-D — Units preference | DM-32UV — Units preference |
|---|---|
| <img src="docs/ux/ke5eua/firmware-d93cde0d/db25d-units-us.png" width="320" alt="DB25-D Display settings, US customary units"> | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-units-us.png" width="240" alt="DM-32UV Display settings, US customary units"> |

| DM-32UV — GPS (metric) | DM-32UV — GPS (US customary) |
|---|---|
| <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-gps-metric.png" width="240" alt="GPS altitude in meters and speed in kilometers per hour"> | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-gps-us.png" width="240" alt="GPS altitude in feet and speed in miles per hour"> |

**DB25-D speaker selection (exclusive output)**

| Built-in speaker | Hand microphone speaker (Night Shift Green) |
|---|---|
| <img src="docs/ux/ke5eua/firmware-d93cde0d/db25d-speaker.png" width="320" alt="DB25-D built-in speaker selected"> | <img src="docs/ux/ke5eua/firmware-d93cde0d/db25d-speaker-handmic.png" width="320" alt="DB25-D hand microphone speaker selected"> |

**DM-32UV experimental ACARS receive** — the message below is a fictional simulator fixture, not a live aircraft reception.

| Receiver screen | Frequency presets | Decoded message |
|---|---|---|
| <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-acars.png" width="200" alt="ACARS receive status and message counter"> | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-acars-presets.png" width="200" alt="ACARS AM receive frequency presets"> | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-acars-message.png" width="200" alt="Fictional decoded aircraft message"> |

**D-STAR and satellite tracking**

| DB25-D — D-STAR (green theme) | DM-32UV — D-STAR (green theme) |
|---|---|
| <img src="docs/ux/ke5eua/firmware-d93cde0d/db25d-dstar.png" width="320" alt="DB25-D D-STAR tools in the green theme"> | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-dstar.png" width="240" alt="DM-32UV D-STAR tools in the green theme"> |

| DB25-D — satellite pass tracking | DM-32UV — satellite pass tracking |
|---|---|
| <img src="docs/ux/ke5eua/firmware-d93cde0d/db25d-satellite.png" width="320" alt="DB25-D satellite track and Doppler-corrected frequencies"> | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-satellite.png" width="240" alt="DM-32UV satellite track and Doppler-corrected frequencies"> |

**Additional custom firmware views**

| Screen | Simulator capture |
|---|---|
| DB25 D ham detail | <img src="docs/ux/ke5eua/firmware-d93cde0d/db25d-ham-detail.png" width="320" alt="DB25 D ham detail"> |
| DM 32UV dstar heard | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-dstar-heard.png" width="240" alt="DM 32UV dstar heard"> |
| DM 32UV gmrs detail | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-gmrs-detail.png" width="240" alt="DM 32UV gmrs detail"> |
| DM 32UV gmrs list | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-gmrs-list.png" width="240" alt="DM 32UV gmrs list"> |
| DM 32UV units | <img src="docs/ux/ke5eua/firmware-d93cde0d/dm32-units.png" width="240" alt="DM 32UV units"> |

[Browse the complete firmware simulator gallery](docs/ux/ke5eua/firmware-d93cde0d/), including the D-STAR heard-caller screen, GMRS list and additional repeater detail views.


### New in 6f3eb19b: MDC-1200 and POCSAG

Actual firmware simulator captures with synthetic received IDs and pager text; no physical RF reception was performed.

| DB25-D — MDC-1200 caller history | DM-32UV — MDC-1200 caller history |
|---|---|
| <img src="docs/ux/ke5eua/firmware-6f3eb19b/db25d-mdc.png" width="320" alt="MDC-1200 single-packet caller history on DB25-D"> | <img src="docs/ux/ke5eua/firmware-6f3eb19b/dm32-mdc.png" width="240" alt="MDC-1200 single-packet caller history on DM-32UV"> |

| DB25-D — POCSAG inbox | DM-32UV — POCSAG inbox |
|---|---|
| <img src="docs/ux/ke5eua/firmware-6f3eb19b/db25d-pocsag.png" width="320" alt="POCSAG baud rate and capcode settings with synthetic pager inbox"> | <img src="docs/ux/ke5eua/firmware-6f3eb19b/dm32-pocsag.png" width="240" alt="POCSAG pager inbox on DM-32UV"> |

| DB25-D — decoded page | DM-32UV — decoded page |
|---|---|
| <img src="docs/ux/ke5eua/firmware-6f3eb19b/db25d-pocsag-message.png" width="320" alt="Synthetic pager message and capcode on DB25-D"> | <img src="docs/ux/ke5eua/firmware-6f3eb19b/dm32-pocsag-message.png" width="240" alt="Synthetic pager message and capcode on DM-32UV"> |

## Capabilities by radio

The following table describes the released configuration and its feature paths. A feature being compiled in does not
mean that every protocol operation has been verified on physical hardware.

| Mode or capability | DB25-D / PRO | DM-32UV |
|---|---|---|
| Analog FM, CTCSS/DCS, DTMF and signaling tones | Enabled | Enabled |
| DMR Tier II voice and data, both slots | Enabled | Enabled |
| DMR Tier III trunking, roaming and supplementary services | Enabled | Enabled |
| P25 Phase 1 conventional and trunking | Enabled | Enabled |
| P25 Phase 2 TDMA trunked voice | Receive only | Receive only |
| NXDN conventional 4800 and 9600 bit/s | Enabled | Enabled |
| YSF / C4FM DN and VW | Enabled | Enabled |
| D-STAR DV and routing fields | Enabled | Enabled |
| M17 | Not included | Not included |
| AM airband, experimental ACARS receive | Not included | Enabled |
| Broadcast FM | Not included | Enabled |
| MDC-1200 single-packet FM PTT ID (experimental) | Encode/decode | Encode/decode |
| POCSAG paging (experimental) | Receive only | Receive only |

| Operating tools and settings | DB25-D / PRO | DM-32UV |
|---|---|---|
| Channel and VFO operation, scan, dual watch | Enabled | Enabled |
| Channel, zone and contact editing; zone sharing | Enabled | Enabled |
| DMR SMS, ARS, GPS, LRRP, TMS and emergency signaling | Enabled | Enabled |
| DMR privacy/AES and NXDN scrambler code paths | Enabled | Enabled |
| APRS AFSK, DMR backend, station list, messaging and host-assisted iGate | Enabled | Enabled |
| GPS position, sky plot, grid locator and satellite TLE pass prediction | Enabled | Enabled |
| Nearby HAM and GMRS directories, KML import via CPS | Enabled | Enabled |
| Extended receive, frequency reference trim and key assignment | Enabled | Enabled |
| Hotspot and single-frequency repeater code paths | Enabled | Enabled |
| Split duplex hotspot | Off | Enabled |
| Host serial link, PPP, TCP, HTTP, web control, KISS, rig control, APRS-IS, mDNS, TFTP and SNMP | Enabled | Enabled |
| Compact DMR ID database and cable programming | Enabled | Enabled |
| Offline native CPS settings, metric / US customary units | Enabled | Enabled |
| Five display themes, KE5EUA splash, highlight colors | Enabled | Enabled |
| Large, extra-large and anti-aliased font options | Off | Enabled |
| Built-in versus hand-microphone speaker selection | Enabled | Off |
| NAND storage code path | Enabled | Off |
| Diagnostics, crash logs, support info and task stack checks | Enabled | Enabled |
| Bluetooth, VOX, vibration, FOTA, voice capture, native USB networking and USRP | Off | Off |
| English UI; Spanish and all additional translations disabled | English only | English only |

D-STAR, MDC-1200, POCSAG and ACARS are host-tested, with physical RF performance on the exact custom builds not
established. Phase 2 is receive-only; other digital-mode transmit/receive capabilities depend on the board provider
and voice codec. Non-amateur-band receive support does not authorize transmission outside permitted bands.

For detailed protocol behavior, see [FM](docs/user/08-fm.md), [DMR](docs/user/09-dmr.md),
[P25](docs/spec/p25.md), [Phase 2](docs/spec/p25-phase2.md), [NXDN](docs/spec/nxdn.md),
[YSF](docs/spec/ysf.md), [D-STAR](docs/spec/dstar.md), [APRS](docs/user/13-aprs.md),
[satellite operation](docs/user/18-satellite.md) and [radio settings](docs/user/17-settings.md).

## Firmware feature matrix

Every public resolved build switch from the released configuration files is listed below. **On** means compiled in; **Off** means disabled or unsupported. These compile-time flags are not individually exposed user settings or proof of physical RF validation.

| Target | Enabled | Disabled |
|---|---:|---:|
| DB25-D / PRO | 85 | 32 |
| DM-32UV | 90 | 27 |

All 117 switches match the latest tested source builds as well as the release configurations. Spanish and every other translation remain off. The JSON manifest feature list enumerates enabled switches; its off list is not an exhaustive list of hardware-unsupported switches.

| Build switch | DB25-D | DM-32UV |
|---|---|---|
| `ACARS` | Off | On |
| `AIR_RX_ADAPT` | On | On |
| `AM_RX` | Off | On |
| `APRS` | On | On |
| `APRS_AFSK` | On | On |
| `APRS_IGATE` | On | On |
| `APRS_RX` | On | On |
| `BCAST_FM` | Off | On |
| `BEEP` | On | On |
| `BENCH_DIAG` | Off | Off |
| `BT` | Off | Off |
| `BT01` | Off | Off |
| `BT_AUDIO` | Off | Off |
| `BT_HOSTLINK` | Off | Off |
| `CHANNEL_EDIT` | On | On |
| `CHANNEL_LIST` | On | On |
| `CONTACT_EDIT` | On | On |
| `CPS_FAST` | On | On |
| `CPS_OPENFW` | On | On |
| `CPS_SETTINGS` | On | On |
| `CRASH_LOG` | On | On |
| `CRASH_SCREEN` | On | On |
| `DEBUGLINK` | On | On |
| `DEBUGLINK_DMRIP` | Off | Off |
| `DEBUG_MEM` | On | On |
| `DIAG` | On | On |
| `DMR` | On | On |
| `DMR_AES` | On | On |
| `DMR_ARS` | On | On |
| `DMR_CONTROL_STATION` | On | On |
| `DMR_EMERGENCY` | On | On |
| `DMR_GPS` | On | On |
| `DMR_IP_GATEWAY` | On | On |
| `DMR_LRRP` | On | On |
| `DMR_PRIVACY` | On | On |
| `DMR_ROAMING` | On | On |
| `DMR_SMS` | On | On |
| `DMR_TMS` | On | On |
| `DMR_TRUNK` | On | On |
| `DMR_TRUNK_GW` | On | On |
| `DMR_TRUNK_SUPL` | On | On |
| `DMR_TRUNK_TX` | On | On |
| `DMR_UDP_COMPRESS` | On | On |
| `DSTAR` | On | On |
| `DTMF` | On | On |
| `DUAL_WATCH` | On | On |
| `FAULT_TRACE` | On | On |
| `FM` | On | On |
| `FM_TX_TONES` | On | On |
| `FONT_AA` | Off | On |
| `FONT_BIG` | Off | On |
| `FONT_XL` | Off | On |
| `FOTA` | Off | Off |
| `FOTA_UNSIGNED` | Off | Off |
| `GPS` | On | On |
| `GPS_SKY` | On | On |
| `HOSTLINK` | On | On |
| `HOTSPOT` | On | On |
| `HOTSPOT_SPLIT` | Off | On |
| `IDDB_COMPACT` | On | On |
| `KE5EUA_GREEN` | On | On |
| `KE5EUA_SPLASH` | On | On |
| `KEY_ASSIGN` | On | On |
| `LANG_DEFAULT_ES` | Off | Off |
| `LANG_DEFAULT_FR` | Off | Off |
| `LANG_DEFAULT_IT` | Off | Off |
| `LANG_DEFAULT_PT` | Off | Off |
| `LANG_DEFAULT_ZH` | Off | Off |
| `LANG_ES` | Off | Off |
| `LANG_FR` | Off | Off |
| `LANG_IT` | Off | Off |
| `LANG_PT` | Off | Off |
| `LANG_ZH` | Off | Off |
| `MDC1200` | On | On |
| `MDNS` | On | On |
| `NAND_STORAGE` | On | Off |
| `NET_APRSIS` | On | On |
| `NET_HTTP` | On | On |
| `NET_KISS` | On | On |
| `NET_PPP` | On | On |
| `NET_RIGCTL` | On | On |
| `NET_TCP` | On | On |
| `NET_USRP` | Off | Off |
| `NET_WEBCTL` | On | On |
| `NXDN` | On | On |
| `NXDN_SCRAMBLER` | On | On |
| `P25` | On | On |
| `P25_PHASE2` | On | On |
| `P25_TRUNK` | On | On |
| `POCSAG` | On | On |
| `REF_TRIM` | On | On |
| `REPEATER_LIST` | On | On |
| `RX_EXT` | On | On |
| `SATELLITE_TLE` | On | On |
| `SCAN` | On | On |
| `SFR` | On | On |
| `SIG_TONES` | On | On |
| `SNMP` | On | On |
| `SPEAKER_SELECT` | On | Off |
| `STUB_ENTRY` | On | On |
| `SUBTONE` | On | On |
| `SUPPORT_INFO` | On | On |
| `TASK_STACKS` | On | On |
| `TFTP` | On | On |
| `TFTP_IDDB` | On | On |
| `UI_COLOR` | On | On |
| `UI_SETTINGS` | On | On |
| `USB` | Off | Off |
| `USB_NETWORK` | Off | Off |
| `USB_SERIAL_REQUEST` | Off | Off |
| `VFO` | On | On |
| `VIBRATE` | Off | Off |
| `VOICE_CAPTURE` | Off | Off |
| `VOX` | Off | Off |
| `YSF` | On | On |
| `ZONE_EDIT` | On | On |
| `ZONE_SHARE` | On | On |

## Desktop CPS v0.4.12

The native Qt desktop editor supports both radios through a USB serial programming cable. Its web-editor-inspired workspace has remembered light/dark appearance, searchable editable tables, mode filters, channel/zone/contact/RX group/DTMF/APRS/DMR ID editing, CSV and qdmr imports and exports, presets, undo/redo, repeater import, nearby lists and satellite TLE profiles. The integrated flasher supports model-specific installation, update and recovery with manifest and identity checks.

### APRS compatibility and ACARS detection

CPS v0.4.12 reads the older and current APRS record formats; it converts changed APRS records for older firmware before writing. The DM-32UV advertises the canonical `ACARS` feature switch, and the web updater recognizes the older `ACARS_RX` report. ACARS remains experimental receive-only; it is not enabled on DB25-D.

### Measurement units

Choose **Metric** (default) or **US customary** from the CPS header. Repeater distances and radius labels are shown in km or miles, with filters retaining the same actual distance. On either radio, choose **Settings > Display > Units**; this preference also appears in CPS Native settings after reading a fresh profile from the updated firmware. Both preferences persist independently. GPS and APRS speed use km/h or mph; GPS and fixed-position altitude use meters or feet; nearby, APRS, DMR and YSF distances use metric or US customary units. Frequencies, coordinates and stored values are unchanged.

| Metric | US customary |
|---|---|
| ![Metric distances](docs/ux/ke5eua/cps-v0.4.10/repeaters-metric.png) | ![US customary distances](docs/ux/ke5eua/cps-v0.4.10/repeaters-combined.png) |

### HAM and GMRS repeater imports

CPS v0.4.12 imports Google Earth KML (including RepeaterBook HAM and myGMRS exports), normalizes frequency, offset, tone, callsign and coordinates, skips unlisted tones, and filters invalid records. HAM and GMRS are separate views, with a combined mode for writing the shared nearby-repeater directory. Choose supported entries, preview the conversion, and upload with backup and readback. Codeplug import creates separate HAM/GMRS zones; eligible GMRS repeater pairs can be transmitted on with the updated firmware and CPS. Known standard GMRS repeater pairs (+5 MHz) are eligible for transmit where the radio permits it; unknown inputs and off-air entries remain receive-only. HAM and GMRS uploads preserve the other service, enforce combined capacity, and skip unlisted tones. Reimport earlier GMRS codeplug entries if they were saved as receive-only. Use only authorized equipment and operation; GMRS equipment certification is not established.

Actual v0.4.12 screenshots below use synthetic KML test data:

| HAM repeaters | GMRS repeaters |
|---|---|
| ![HAM import](docs/ux/ke5eua/cps-v0.4.12/repeaters-ham.png) | ![GMRS import](docs/ux/ke5eua/cps-v0.4.12/repeaters-gmrs.png) |

![Combined repeater upload](docs/ux/ke5eua/cps-v0.4.12/repeaters-combined.png)

### CPS screenshots — codeplug, settings and firmware flasher

The codeplug, settings and satellite captures below are from v0.4.10; the firmware flasher captures are from v0.4.12. All show the actual CPS running locally. Codeplug records, offline settings profiles and satellite orbital elements are illustrative fixtures; no connected radio was read, changed or flashed. The firmware verification screens use the actual released BIN and JSON files and show local validation only.

**Codeplug editing and digital modes**

| Dark codeplug editor | Light codeplug editor |
|---|---|
| ![Dark mode channel editor with multiple RF modes](docs/ux/ke5eua/cps-v0.4.10/codeplug-dark.png) | ![Light mode channel editor with multiple RF modes](docs/ux/ke5eua/cps-v0.4.10/codeplug-light.png) |

| Separate imported HAM/GMRS zones | Radio identity and D-STAR station settings |
|---|---|
| ![Separate HAM and GMRS codeplug zones](docs/ux/ke5eua/cps-v0.4.10/ham-gmrs-zones.png) | ![Radio and digital station settings](docs/ux/ke5eua/cps-v0.4.10/radio-digital-settings.png) |

| D-STAR channel editor | P25 channel editor |
|---|---|
| <img src="docs/ux/ke5eua/cps-v0.4.10/channel-dstar.png" width="360" alt="D-STAR channel editor and repeater routing fields"> | <img src="docs/ux/ke5eua/cps-v0.4.10/channel-p25.png" width="360" alt="P25 receive-only channel editor"> |

**Offline native settings and satellites**

| Example offline settings profile (DB25-D) | Display settings filtered to Units and Theme |
|---|---|
| ![Native settings, edited brightness, theme, units and audio output](docs/ux/ke5eua/cps-v0.4.10/native-settings.png) | ![Display settings offline, US customary units and green theme](docs/ux/ke5eua/cps-v0.4.10/native-display.png) |

![Satellite profiles loaded from synthetic TLE fixtures; no installed radio inventory read](docs/ux/ke5eua/cps-v0.4.10/satellite-profiles.png)

**Firmware flasher**

| DB25-D — matched release image | DM-32UV — matched release image |
|---|---|
| ![DB25-D firmware manifest and image verified](docs/ux/ke5eua/cps-v0.4.12/flasher-db25d.png) | ![DM-32UV firmware manifest and image verified](docs/ux/ke5eua/cps-v0.4.12/flasher-dm32.png) |

The DM-1701 is supported by the CPS flasher only. No DM-1701 firmware is included or verified:

![DM-1701 flash-only DFU mode, no image selected](docs/ux/ke5eua/cps-v0.4.12/flasher-dm1701.png)

[Browse the complete CPS v0.4.10 screenshot gallery](docs/ux/ke5eua/cps-v0.4.10/). Historical screenshots are retained in the older version folders.

### MDC-1200 and pager settings in CPS v0.4.12

Read a fresh native settings profile from either updated radio. The MDC unit ID, RX decode toggle, and PTT send position are editable offline, together with pager baud and capcode settings.

![Actual CPS v0.4.12 native MDC settings using a simulated profile](docs/ux/ke5eua/cps-v0.4.12/MDC-1200-native-settings-simulated.png)

### Offline radio settings

Both release images advertise `CPS_SETTINGS`. Read the settings profile once from an unlocked radio, save it, edit the typed values offline, and reconnect the same radio and firmware to explicitly write changes. The CPS checks the model, UID, revision and original values; it verifies writes and persistence status. Writes are sequential, not atomic: reread before retrying a failed write. Read a new profile after upgrading firmware and reread the codeplug after changing native settings.

The editor covers ordinary editable native Settings menu rows (77 descriptors in the host fixture, including unavailable rows; per-model lists differ). It does **not** yet cover every specialized screen: privacy credentials/type, fixed coordinates, signal-tone steps, roaming tools, VFO and advanced APRS fields beyond the codeplug editor require dedicated workflows. Hidden calibration, resets, diagnostics and compile-time switches are not ordinary settings. No live screen mirroring or remote-key editor is exposed.

### Full screenshot archive

All screenshot sets are retained in the repository. Open any folder to see the individual full-resolution images.

| Gallery | Contents |
|---|---|
| [Custom radio branding](docs/ux/ke5eua/) | Both startup logos and Night Shift Green previews |
| [Custom firmware at d93cde0d](docs/ux/ke5eua/firmware-d93cde0d/) | Nearby repeaters, US customary units, speaker selection, D-STAR, satellite tracking and ACARS |
| [Custom firmware at 6f3eb19b](docs/ux/ke5eua/firmware-6f3eb19b/) | MDC-1200 and POCSAG on both models |
| [CPS v0.4.12](docs/ux/ke5eua/cps-v0.4.12/) | Latest KML importer, MDC native settings and all three flasher targets |
| [CPS v0.4.10](docs/ux/ke5eua/cps-v0.4.10/) | Codeplug, modes, radio settings, repeaters, satellites and flashing |
| [CPS v0.4.9](docs/ux/ke5eua/cps-v0.4.9/) · [v0.4.7](docs/ux/ke5eua/cps-v0.4.7/) · [v0.4.3](docs/ux/ke5eua/cps-v0.4.3/) | Historical CPS screenshots |
| [160 × 128](docs/ux/screens/160x128/) · [240 × 320](docs/ux/screens/240x320/) | Complete shared firmware simulator galleries by display geometry |
| [160 × 128 contact sheet](docs/ux/screens/sheets/160x128.png) · [240 × 320 contact sheet](docs/ux/screens/sheets/240x320.png) | All standard simulator screens in one image per display size |

### Installation

- Linux x86_64: `chmod +x KE5EUA-RadioFoundry-CPS-v0.4.12-x86_64.AppImage` then run it; use `--appimage-extract-and-run` if FUSE is unavailable.
- Ubuntu/Zorin/Debian: `sudo apt install ./ke5eua-radiofoundry-cps_0.4.12_all.deb`.
- Fedora/RPM: `sudo dnf install ./ke5eua-radiofoundry-cps-0.4.12-1.noarch.rpm`.
- Windows x64: extract the entire portable ZIP, then run `KE5EUA-RadioFoundry-CPS.exe`. Use `Smoke-test.cmd` to check the bundled runtime.

Use the matched BIN and JSON for the exact radio model. Verify the published SHA-256 sums, back up the codeplug, preserve the appropriate stock codec, use stable power and have a known-good recovery path. The proprietary codec is **not included**.

## Validation and build results

### Published release (6f3eb19b)

| Target | Application bytes | Distributed BIN bytes | Application flash free | Static RAM free |
|---|---:|---:|---:|---:|
| DB25-D / PRO | 842,048 | 846,144 (install) | 54,976 | 42,784 |
| DM-32UV | 868,024 | 868,024 | 33,096 | 14,608 |

Both firmware builds and stack checks passed with C-SKY GCC 15.2.0, LTO disabled. Both meet the required 128-byte stack reserve, with zero excess beyond that reserve at the limiting task. No final compiler warnings were reported. The host regression suite included D-STAR (125 checks), ACARS (184), the combined APRS/ACARS/POCSAG/MDC path (911), settings, UI flow and independent MDC wire/PCM tests. CPS v0.4.12 passed 193 automated tests including the C descriptor shim, matching manifests and wrong-model rejection. See TEST-RESULTS.txt within the firmware ZIP.

Windows x64 launcher cross-compiled with Go 1.25.5; all pinned runtime files, application payload and ZIP integrity verified. RPM built with nFPM 2.48.0; header, dependencies, payload and extracted Qt/Node/USB DFU startup verified. Native Windows execution and Fedora installation remain untested.

Physical RF reception, transmit timing/deviation and on-air interoperability are unverified. The screenshots show host simulator and desktop fixture data only. Full upstream CI and physical radio writes are not claimed.

### Synced source (25239cfc; identical firmware source tree at 00562881)

| Target | Application bytes | Install/application BIN bytes | Application flash free | Static RAM free |
|---|---:|---:|---:|---:|
| DB25-D / PRO | 843,416 | 847,512 | 53,608 | 42,776 |
| DM-32UV | 869,448 | 869,448 | 31,672 | 14,592 |

Both builds and stack checks passed with the same release configuration and C-SKY GCC 15.2.0. The targeted
regressions passed for radio core (including APRS and P25 Phase 2), DMR calls, trunking/access, SCT, D-STAR,
custom repeater and speaker functions, ACARS, POCSAG, MDC-1200 and native settings descriptors. No full CI,
physical hardware validation or CPS release requalification is claimed for the synced revision. These are
development build results, not replacement release downloads.

## Using MDC-1200 and POCSAG

- **MDC-1200:** configure the unit ID (nonzero for TX), decode toggle and PTT send position (beginning, end, both or off) in native settings. TX defaults off and the normal FM PTT transmit checks still apply. Tools > MDC-1200 IDs shows the four latest valid single-packet IDs in volatile history. Double-packet commands, emergency signaling and selective-call control are not implemented.
- **POCSAG:** use Tools > POCSAG RX on an FM receive-only channel. Select 512, 1200 or 2400 bit/s and a capcode filter (all addresses by default). The four-message volatile inbox supports numeric and 7-bit text; leaving the tool stops reception. No paging TX is implemented.
- Both are experimental. See [MDC-1200](docs/spec/mdc1200.md) and [POCSAG](docs/spec/pocsag.md) for implementation details and test limitations.

## Build both radios

Requires C-SKY GCC 15.2.0, Python and GNU Make, plus initialized submodules. See [toolchain setup](docs/dev/building.md). To reproduce the release configuration, check out the published tag and use the resolved per-model configuration text from the release ZIP; prefix each switch with `CONFIG_`. The released build used `LTO=0`.

```sh
git clone --branch ke5eua-2026.12.28-cps-0.4.12 https://github.com/ke5eua/RadioFoundry.git
cd RadioFoundry
git submodule update --init --recursive
# Set RELEASE_DIR to the extracted firmware ZIP directory (absolute path).
for board in db25d dm32; do
    mapfile -t flags < <(sed 's/^/CONFIG_/' "$RELEASE_DIR/$board-config.txt")
    make BOARD="$board" LTO=0 -j4 "${flags[@]}" all stack-check
done
make -C tests/host run-dstar run-radiofoundry-port run-pocsag run-mdc run-mdc-integration
```

The configuration reproduces the enabled/disabled choices, not necessarily byte-identical binaries (build timestamps and toolchain environment also matter). Firmware is provided under [MIT](LICENSE); see [AUTHORS](AUTHORS), [CONTRIBUTORS](CONTRIBUTORS) and [LICENSES](LICENSES).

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
| [Retevis RT10](docs/spec/hardware-rt10.md) | ● | ● | ● | Boots from the boot ROM with the host link, stub entry, the watchdog and the crash log. FM receive with CTCSS/DCS decode, FM transmit, DMR transmit and receive with the radio's own codec, P25 (conventional and trunked, Phase 1 and 2), NXDN, YSF and DMR Tier III trunking on stored channels, and APRS transmit work on the radio. |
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
| Privacy and encryption | Motorola Basic Privacy, Anytone 16-bit Basic Privacy; AES-256 voice per the DMR Association interoperability profile ([no radio checks recorded yet](docs/feature-matrix.md#checked-on-each-radio)) | ARC4 per the DMR Association interoperability profile; AES-256 voice to radios of other makes confirmed on every radio |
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
