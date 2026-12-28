# KE5EUA RadioFoundry

Custom multi-mode digital radio firmware and desktop programming software for the **Radioddity DB25-D / PRO** and
**Baofeng DM-32UV**.

Maintained by Michael D. Hopwood Jr. (KE5EUA), based on the open-source
[RadioFoundry project](https://github.com/RadioFoundry/RadioFoundry).

**Development and release source:** [KE5EUA feature branch](https://github.com/ke5eua/RadioFoundry/tree/ke5eua/repeater-acars-speaker). The default `main` branch remains upstream-compatible.

**[Download latest release](https://github.com/ke5eua/RadioFoundry/releases/tag/ke5eua-2026.12.28-cps-0.4.12)**
 · [Features](#capabilities-by-radio) · [Screenshots](#screenshots) · [CPS](#desktop-cps-v0412)
 · [Installation](#installation) · [Building](#build-both-radios)

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/db25d-green.png" width="320" alt="Radioddity DB25-D / PRO — Night Shift Green"><br>**Radioddity DB25-D / PRO — Night Shift Green** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/dm32-green.png" width="240" alt="Baofeng DM-32UV — Night Shift Green"><br>**Baofeng DM-32UV — Night Shift Green** |

## Supported radios

| Radio | Build target | Display | Firmware |
|---|---|---|---|
| Radioddity DB25-D / PRO | `db25d` | 160 × 128 | Install BIN (includes BL2) |
| Baofeng DM-32UV | `dm32` | 240 × 320 | Application BIN |

The DM-1701 is supported by the CPS USB DFU flasher only; this fork does not build or distribute firmware for it.
Other upstream radios are outside this fork's release scope.

## Downloads

**Release:** December 28, 2026 · Firmware `6f3eb19b` · Desktop CPS **v0.4.12**

| Radio | Firmware BIN | JSON manifest |
|---|---|---|
| DB25-D / PRO | [Download BIN](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/rfoundry-db25d-ke5eua-mdc-pocsag-6f3eb19b.bin) | [Download JSON](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/rfoundry-db25d-ke5eua-mdc-pocsag-6f3eb19b.json) |
| DM-32UV | [Download BIN](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/rfoundry-dm32-ke5eua-mdc-pocsag-6f3eb19b.bin) | [Download JSON](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/rfoundry-dm32-ke5eua-mdc-pocsag-6f3eb19b.json) |

[Both firmware builds (ZIP)](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/KE5EUA-RadioFoundry-MDC-POCSAG-6f3eb19b-Firmware.zip) — includes both BIN/JSON pairs,
resolved configurations, source patch and test report.

| Desktop CPS v0.4.12 | Download |
|---|---|
| Linux x86_64 | [AppImage](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/KE5EUA-RadioFoundry-CPS-v0.4.12-x86_64.AppImage) |
| Ubuntu / Debian / Zorin | [DEB](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/ke5eua-radiofoundry-cps_0.4.12_all.deb) |
| Fedora / RPM-based Linux | [RPM](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/ke5eua-radiofoundry-cps-0.4.12-1.noarch.rpm) |
| Windows x64 | [Portable ZIP](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/KE5EUA-RadioFoundry-CPS-v0.4.12-Windows-x64.zip) |
| CPS source | [Source ZIP](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/KE5EUA-RadioFoundry-CPS-v0.4.12-Source.zip) |

[SHA-256 checksums](https://github.com/ke5eua/RadioFoundry/releases/download/ke5eua-2026.12.28-cps-0.4.12/KE5EUA-RadioFoundry-6f3eb19b-CPS-0.4.12-SHA256SUMS-all-assets.txt) · [All releases](https://github.com/ke5eua/RadioFoundry/releases)

Use the matching BIN and JSON for your model. The proprietary voice codec is not included.

## Capabilities by radio

| Modes and features | DB25-D / PRO | DM-32UV |
|---|:---:|:---:|
| Analog FM, CTCSS/DCS, DTMF | Enabled | Enabled |
| DMR Tier II and Tier III trunking | Enabled | Enabled |
| DMR messaging, roaming, position, emergency and privacy/AES | Enabled | Enabled |
| P25 Phase 1 conventional / trunked | Enabled | Enabled |
| P25 Phase 2 TDMA | RX only | RX only |
| NXDN 4800 / 9600, YSF / C4FM, D-STAR DV | Enabled | Enabled |
| MDC-1200 PTT ID | Encode/decode* | Encode/decode* |
| POCSAG paging | RX only* | RX only* |
| AM airband | — | RX only |
| ACARS | — | RX only* |
| Broadcast FM | — | RX only |
| APRS (AFSK and DMR), host-assisted iGate | Enabled | Enabled |
| GPS, satellite tracking (TLE and Doppler) | Enabled | Enabled |
| HAM and GMRS nearby repeaters | Enabled | Enabled |
| Scan, dual watch, VFO and channel editing | Enabled | Enabled |
| Hotspot and single-frequency repeating | Enabled | Enabled |
| Split duplex hotspot | — | Enabled |
| Serial host networking, PPP and IP services | Enabled | Enabled |
| Diagnostics, crash logs and compact DMR ID database | Enabled | Enabled |
| Offline native CPS settings | Enabled | Enabled |
| Metric / US customary units | Enabled | Enabled |
| Five color themes and KE5EUA startup logo | Enabled | Enabled |
| Built-in / hand-mic speaker selection | Enabled | — |
| Large and anti-aliased fonts | — | Enabled |
| NAND storage path | Enabled | — |
| Spanish and other translations, M17, Bluetooth, VOX, FOTA, native USB networking | — | — |

\* Experimental. **Enabled** means compiled in, not independently verified on physical radios for this release.
Phase 2 is receive-only; voice and transmit capabilities of the other digital modes depend on the radio provider and codec.
Use only legally authorized frequencies and equipment. GMRS equipment certification is not established.

| Build switches | DB25-D / PRO | DM-32UV |
|---|---:|---:|
| Enabled | 85 | 90 |
| Disabled | 32 | 27 |

[Full firmware feature matrix](#firmware-feature-matrix) · [Radio user manual](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/user/README.md)

## Desktop CPS v0.4.12

One desktop application for programming both radios, with light and dark appearance.

- Edit channels, zones, contacts, RX groups, DTMF, APRS, DMR IDs and digital mode parameters.
- Import and export CSV, qdmr YAML and codeplug files; use presets and undo/redo.
- Read native radio settings, save a profile, edit offline, and explicitly write and verify changes later.
- Import Google Earth KML, including RepeaterBook HAM and myGMRS exports. Separate HAM and GMRS views preserve
  the other service on upload; the combined view manages the shared nearby directory. Unlisted tones are skipped.
  Valid standard GMRS +5 MHz repeater pairs can be used where permitted; unknown inputs remain RX-only.
- Manage satellite TLEs and radio profiles; choose metric or US customary display units. The radio and CPS preferences persist independently.
- Flash, update or recover firmware with model and image checks. DM-1701 is flasher-only.

Native settings cover ordinary editable Settings menu rows, not every specialized screen or hidden calibration. No live screen mirroring is required.
Read a new profile after a firmware upgrade. Writes are sequential; reread before retrying a failed write.

<img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.12/repeaters-combined.png" width="900" alt="CPS v0.4.12 combined HAM and GMRS repeater import">

*Combined HAM/GMRS KML importer — synthetic data.*

## Screenshots

All 67 custom firmware and CPS images are included on this page, organized by feature and version. Expand a gallery to
view its screenshots. Firmware images are simulator captures; CPS images show the actual desktop application with
test data or locally verified released files. No live RF reception or hardware flashing is implied.

<details>
<summary><strong>Startup artwork and display themes</strong></summary>

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/db25d-logo.png" width="320" alt="DB25-D startup artwork"><br>**DB25-D startup artwork** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/dm32-logo.png" width="240" alt="DM-32UV startup artwork"><br>**DM-32UV startup artwork** |

Both radios have Dark, Light, High Contrast, Night (red), and Night Shift Green; select **Settings > Display > Theme**.
Eight highlight colors are available outside the single-color night themes.

</details>

<details>
<summary><strong>MDC-1200 and POCSAG — both radios</strong></summary>

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-6f3eb19b/db25d-mdc.png" width="320" alt="DB25-D MDC-1200 caller history"><br>**DB25-D MDC-1200 caller history** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-6f3eb19b/dm32-mdc.png" width="240" alt="DM-32UV MDC-1200 caller history"><br>**DM-32UV MDC-1200 caller history** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-6f3eb19b/db25d-pocsag.png" width="320" alt="DB25-D POCSAG inbox"><br>**DB25-D POCSAG inbox** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-6f3eb19b/dm32-pocsag.png" width="240" alt="DM-32UV POCSAG inbox"><br>**DM-32UV POCSAG inbox** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-6f3eb19b/db25d-pocsag-message.png" width="320" alt="DB25-D decoded test page"><br>**DB25-D decoded test page** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-6f3eb19b/dm32-pocsag-message.png" width="240" alt="DM-32UV decoded test page"><br>**DM-32UV decoded test page** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.12/MDC-1200-native-settings-simulated.png" width="440" alt="CPS v0.4.12 native MDC settings"><br>**CPS v0.4.12 native MDC settings** |  |

MDC supports single-packet IDs, with PTT send off by default. POCSAG supports 512, 1200 and 2400 bit/s, numeric and text pages, and a capcode filter. Both are experimental.

</details>

<details>
<summary><strong>HAM / GMRS nearby repeaters and measurement units</strong></summary>

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/db25d-repeater-list.png" width="320" alt="DB25-D HAM list · km"><br>**DB25-D HAM list · km** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/db25d-repeater-list-us.png" width="320" alt="DB25-D HAM list · mi"><br>**DB25-D HAM list · mi** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/db25d-ham-detail.png" width="320" alt="DB25-D HAM detail"><br>**DB25-D HAM detail** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/db25d-gmrs-detail.png" width="320" alt="DB25-D GMRS detail"><br>**DB25-D GMRS detail** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-gmrs-list.png" width="240" alt="DM-32UV GMRS list"><br>**DM-32UV GMRS list** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-gmrs-detail.png" width="240" alt="DM-32UV GMRS detail · metric"><br>**DM-32UV GMRS detail · metric** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-gmrs-detail-us.png" width="240" alt="DM-32UV GMRS detail · US customary"><br>**DM-32UV GMRS detail · US customary** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/db25d-units-us.png" width="320" alt="DB25-D units"><br>**DB25-D units** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-units.png" width="240" alt="DM-32UV metric units"><br>**DM-32UV metric units** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-units-us.png" width="240" alt="DM-32UV US customary units"><br>**DM-32UV US customary units** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-gps-metric.png" width="240" alt="GPS · metric"><br>**GPS · metric** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-gps-us.png" width="240" alt="GPS · US customary"><br>**GPS · US customary** |

</details>

<details>
<summary><strong>D-STAR and satellite tracking</strong></summary>

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/db25d-dstar.png" width="320" alt="DB25-D D-STAR tools"><br>**DB25-D D-STAR tools** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-dstar.png" width="240" alt="DM-32UV D-STAR tools"><br>**DM-32UV D-STAR tools** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-dstar-heard.png" width="240" alt="DM-32UV D-STAR heard caller"><br>**DM-32UV D-STAR heard caller** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-satellite.png" width="240" alt="DM-32UV satellite tracking"><br>**DM-32UV satellite tracking** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/db25d-satellite.png" width="320" alt="DB25-D satellite tracking"><br>**DB25-D satellite tracking** |  |

</details>

<details>
<summary><strong>DB25-D speaker selection · DM-32UV ACARS</strong></summary>

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/db25d-speaker.png" width="320" alt="Built-in speaker"><br>**Built-in speaker** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/db25d-speaker-handmic.png" width="320" alt="Hand microphone speaker"><br>**Hand microphone speaker** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-acars.png" width="240" alt="ACARS receive status"><br>**ACARS receive status** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-acars-presets.png" width="240" alt="ACARS frequency presets"><br>**ACARS frequency presets** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/firmware-d93cde0d/dm32-acars-message.png" width="240" alt="Fictional decoded ACARS message"><br>**Fictional decoded ACARS message** |  |

</details>

<details>
<summary><strong>CPS v0.4.12 — repeater imports and firmware flasher</strong></summary>

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.12/repeaters-ham.png" width="440" alt="HAM repeater import"><br>**HAM repeater import** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.12/repeaters-gmrs.png" width="440" alt="GMRS repeater import"><br>**GMRS repeater import** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.12/flasher-db25d.png" width="440" alt="DB25-D matched BIN/JSON"><br>**DB25-D matched BIN/JSON** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.12/flasher-dm32.png" width="440" alt="DM-32UV matched BIN/JSON"><br>**DM-32UV matched BIN/JSON** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.12/flasher-dm1701.png" width="440" alt="DM-1701 flash-only mode"><br>**DM-1701 flash-only mode** |  |

</details>

<details>
<summary><strong>CPS v0.4.10 — historical gallery</strong></summary>

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/channel-dstar.png" width="440" alt="D-STAR channel editor"><br>**D-STAR channel editor** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/channel-p25.png" width="440" alt="P25 channel editor"><br>**P25 channel editor** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/codeplug-dark.png" width="440" alt="Dark codeplug editor"><br>**Dark codeplug editor** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/codeplug-light.png" width="440" alt="Light codeplug editor"><br>**Light codeplug editor** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/flasher-db25d.png" width="440" alt="DB25-D flasher"><br>**DB25-D flasher** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/flasher-dm1701.png" width="440" alt="DM-1701 DFU flasher"><br>**DM-1701 DFU flasher** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/flasher-dm32.png" width="440" alt="DM-32UV flasher"><br>**DM-32UV flasher** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/ham-gmrs-zones.png" width="440" alt="Separate HAM / GMRS zones"><br>**Separate HAM / GMRS zones** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/native-display.png" width="440" alt="Native display and units settings"><br>**Native display and units settings** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/native-settings.png" width="440" alt="Offline native settings"><br>**Offline native settings** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/radio-digital-settings.png" width="440" alt="Digital radio settings"><br>**Digital radio settings** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/repeaters-combined.png" width="440" alt="Combined repeater directory"><br>**Combined repeater directory** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/repeaters-gmrs.png" width="440" alt="GMRS repeater import"><br>**GMRS repeater import** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/repeaters-ham.png" width="440" alt="HAM repeater import"><br>**HAM repeater import** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/repeaters-metric.png" width="440" alt="Metric repeater distances"><br>**Metric repeater distances** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.10/satellite-profiles.png" width="440" alt="Satellite profiles"><br>**Satellite profiles** |

</details>

<details>
<summary><strong>CPS v0.4.9 — historical gallery</strong></summary>

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.9/repeaters-combined.png" width="440" alt="Combined repeater directory"><br>**Combined repeater directory** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.9/repeaters-gmrs.png" width="440" alt="GMRS repeater import"><br>**GMRS repeater import** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.9/repeaters-ham.png" width="440" alt="HAM repeater import"><br>**HAM repeater import** |  |

</details>

<details>
<summary><strong>CPS v0.4.7 — historical gallery</strong></summary>

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.7/repeaters-combined.png" width="440" alt="Combined repeater directory"><br>**Combined repeater directory** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.7/repeaters-gmrs.png" width="440" alt="GMRS repeater import"><br>**GMRS repeater import** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.7/repeaters-ham.png" width="440" alt="HAM repeater import"><br>**HAM repeater import** |  |

</details>

<details>
<summary><strong>CPS v0.4.3 — historical gallery</strong></summary>

| | |
|:---:|:---:|
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.3/codeplug-dark.png" width="440" alt="Dark codeplug editor"><br>**Dark codeplug editor** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.3/codeplug-light.png" width="440" alt="Light codeplug editor"><br>**Light codeplug editor** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.3/firmware-flasher.png" width="440" alt="Firmware flasher"><br>**Firmware flasher** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.3/native-settings.png" width="440" alt="Offline native settings"><br>**Offline native settings** |
| <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.3/repeaters.png" width="440" alt="Repeater import"><br>**Repeater import** | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/ke5eua/cps-v0.4.3/satellites.png" width="440" alt="Satellite profiles"><br>**Satellite profiles** |

</details>

<details>
<summary><strong>Standard radio interface — FM, DMR, GPS, themes and menus</strong></summary>

Shared upstream simulator screens at the supported display sizes. The simulator configuration may differ from these firmware releases.

| Screen | DB25-D display size | DM-32UV display size |
|---|---|---|
| FM VFO | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/home_vfo.png" width="240" alt="160 by 128 FM VFO simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/home_vfo.png" width="180" alt="240 by 320 FM VFO simulator screen"> |
| DMR home / last heard | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/home_dmr_lastheard.png" width="240" alt="160 by 128 DMR home / last heard simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/home_dmr_lastheard.png" width="180" alt="240 by 320 DMR home / last heard simulator screen"> |
| Dual watch | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/home_dual.png" width="240" alt="160 by 128 Dual watch simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/home_dual.png" width="180" alt="240 by 320 Dual watch simulator screen"> |
| Channel list | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/channels.png" width="240" alt="160 by 128 Channel list simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/channels.png" width="180" alt="240 by 320 Channel list simulator screen"> |
| Channel editor | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/channel.png" width="240" alt="160 by 128 Channel editor simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/channel.png" width="180" alt="240 by 320 Channel editor simulator screen"> |
| Zones | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/zones.png" width="240" alt="160 by 128 Zones simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/zones.png" width="180" alt="240 by 320 Zones simulator screen"> |
| Contacts | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/contacts.png" width="240" alt="160 by 128 Contacts simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/contacts.png" width="180" alt="240 by 320 Contacts simulator screen"> |
| DMR messaging | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/messages.png" width="240" alt="160 by 128 DMR messaging simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/messages.png" width="180" alt="240 by 320 DMR messaging simulator screen"> |
| GPS sky view | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/gps_sky.png" width="240" alt="160 by 128 GPS sky view simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/gps_sky.png" width="180" alt="240 by 320 GPS sky view simulator screen"> |
| APRS station details | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/aprs_station.png" width="240" alt="160 by 128 APRS station details simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/aprs_station.png" width="180" alt="240 by 320 APRS station details simulator screen"> |
| Satellite pass prediction | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/satellite_passes.png" width="240" alt="160 by 128 Satellite pass prediction simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/satellite_passes.png" width="180" alt="240 by 320 Satellite pass prediction simulator screen"> |
| Scan actions | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/scan_actions.png" width="240" alt="160 by 128 Scan actions simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/scan_actions.png" width="180" alt="240 by 320 Scan actions simulator screen"> |
| Hotspot | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/hotspot.png" width="240" alt="160 by 128 Hotspot simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/hotspot.png" width="180" alt="240 by 320 Hotspot simulator screen"> |
| Sound settings | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/settings_sound.png" width="240" alt="160 by 128 Sound settings simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/settings_sound.png" width="180" alt="240 by 320 Sound settings simulator screen"> |
| Light theme | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/home_dmr__light.png" width="240" alt="160 by 128 Light theme simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/home_dmr__light.png" width="180" alt="240 by 320 Light theme simulator screen"> |
| High contrast theme | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/home_dmr__high_contrast.png" width="240" alt="160 by 128 High contrast theme simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/home_dmr__high_contrast.png" width="180" alt="240 by 320 High contrast theme simulator screen"> |
| Night red theme | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/home_dmr__night.png" width="240" alt="160 by 128 Night red theme simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/home_dmr__night.png" width="180" alt="240 by 320 Night red theme simulator screen"> |
| Light blue accent | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/160x128/home_dmr__light_blue.png" width="240" alt="160 by 128 Light blue accent simulator screen"> | <img src="https://github.com/ke5eua/RadioFoundry/raw/5352fb7cd764a17b0c5e10bf9f4a8f00531022d8/docs/ux/screens/240x320/home_dmr__light_blue.png" width="180" alt="240 by 320 Light blue accent simulator screen"> |

</details>

### Full screenshot archive

| Gallery | Browse |
|---|---|
| Custom firmware and CPS | [All versioned screenshots](https://github.com/ke5eua/RadioFoundry/tree/ke5eua/repeater-acars-speaker/docs/ux/ke5eua/) |
| DB25-D display size | [All 160 × 128 screens](https://github.com/ke5eua/RadioFoundry/tree/ke5eua/repeater-acars-speaker/docs/ux/screens/160x128/) · [Contact sheet](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/ux/screens/sheets/160x128.png) |
| DM-32UV display size | [All 240 × 320 screens](https://github.com/ke5eua/RadioFoundry/tree/ke5eua/repeater-acars-speaker/docs/ux/screens/240x320/) · [Contact sheet](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/ux/screens/sheets/240x320.png) |
| Other upstream display sizes | [Complete simulator gallery](https://github.com/ke5eua/RadioFoundry/tree/ke5eua/repeater-acars-speaker/docs/ux/screens/) |

## Installation

1. Download the CPS package for your operating system and the correct firmware BIN/JSON pair.
2. Verify SHA-256 checksums and back up your codeplug. Preserve the appropriate original voice codec and a known-good
   recovery path.
3. Open the CPS **Firmware flasher**, select the exact radio model and operation, then select the matching files.
   Follow the model-specific steps with stable power; do not disconnect while writing.
4. Read the radio again after updating firmware, and create a fresh native settings profile.

| Platform | Run or install |
|---|---|
| AppImage | `chmod +x KE5EUA-RadioFoundry-CPS-v0.4.12-x86_64.AppImage`, then run it |
| Ubuntu / Debian / Zorin | `sudo apt install ./ke5eua-radiofoundry-cps_0.4.12_all.deb` |
| Fedora | `sudo dnf install ./ke5eua-radiofoundry-cps-0.4.12-1.noarch.rpm` |
| Windows x64 | Extract the entire ZIP and run `KE5EUA-RadioFoundry-CPS.exe` |

See [installation guidance](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/user/02-installing.md) and [radio-specific instructions](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/user/23-radios.md).
For AppImage without FUSE, use `--appimage-extract-and-run`. Windows includes `Smoke-test.cmd`.

## Build and test status

| Firmware source | DB25-D flash free | DM-32UV flash free |
|---|---:|---:|
| Published release `6f3eb19b` | 54,976 bytes | 33,096 bytes |
| Synced firmware `25239cfc` | 53,608 bytes | 31,672 bytes |

Both targets compiled and passed stack checks with C-SKY GCC 15.2.0 and `LTO=0`. The release passed host regressions
for the custom features, and CPS v0.4.12 passed 193 automated tests. Physical RF testing and full upstream CI are
not claimed; Windows native execution and Fedora installation remain untested.

The tested source tree at `25239cfc` and its identical merge tree at `00562881` include upstream through
`eca1b721`. These development builds have not replaced the published BIN/JSON pairs.
The fork's `main` branch stays upstream-compatible; custom work lives on
[`ke5eua/repeater-acars-speaker`](https://github.com/ke5eua/RadioFoundry/tree/ke5eua/repeater-acars-speaker).

<details>
<summary><strong>Detailed validation and memory usage</strong></summary>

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

</details>

## Firmware feature matrix

All 117 resolved configuration switches are identical between the published release and the synced development
builds. On means compiled in; Off means disabled or unsupported.

<details>
<summary><strong>Expand all 117 build switches</strong></summary>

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

</details>

## Build both radios

C-SKY GCC 15.2.0, Python, Bash, GNU Make and initialized submodules are required. Download the firmware ZIP and
set `RELEASE_DIR` to its extracted directory. See [toolchain setup](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/dev/building.md).

```bash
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

This reproduces the configured feature choices, not necessarily identical binary bytes.
To work on the latest source, check out the custom feature branch instead of the published tag.

## Documentation

- [User manual](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/user/README.md) and [radio settings](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/user/17-settings.md)
- [Protocol specifications](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/spec/README.md), including [D-STAR](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/spec/dstar.md),
  [P25 Phase 2](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/spec/p25-phase2.md), [MDC-1200](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/spec/mdc1200.md) and [POCSAG](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/spec/pocsag.md)
- [Developer guide](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/dev/README.md), [build configuration](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/build-config.md), and [testing](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/testing/README.md)
- [Upstream feature matrix](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/feature-matrix.md) and [on-air coverage](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/testing/on-air-coverage.md)

## License and credits

RadioFoundry firmware is [MIT licensed](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/LICENSE). The desktop CPS is GPL-3.0-or-later with its own third-party
notices in the source ZIP. The radio codec is proprietary and never distributed here. This fork retains the authorship,
licensing and clean-room rules of the original project.

[AUTHORS](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/AUTHORS) · [CONTRIBUTORS](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/CONTRIBUTORS) · [Third-party licenses](https://github.com/ke5eua/RadioFoundry/tree/ke5eua/repeater-acars-speaker/LICENSES/) · [FORKING](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/FORKING.md)
 · [Clean-room policy](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/CLEANROOM.md) · [Upstream](https://github.com/RadioFoundry/RadioFoundry)

## Acknowledgements

<details>
<summary><strong>Original RadioFoundry project acknowledgements</strong></summary>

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

</details>

## Contributing

Follow the [contribution guidelines](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/docs/dev/contributing.md). Report issues with the radio model, firmware revision
and steps to reproduce. Read [AGENTS.md](https://github.com/ke5eua/RadioFoundry/blob/ke5eua/repeater-acars-speaker/AGENTS.md) before making code changes.

## Layout

<details>
<summary><strong>Repository structure</strong></summary>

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

</details>

## Radios and status

The upstream registry below is retained for contributor tooling and reference only; it is not a list of KE5EUA
release targets.

<details>
<summary><strong>Upstream board registry</strong></summary>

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

● done · ◐ partly tested · ○ not yet

</details>
