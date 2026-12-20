# Project HORUS

**H**ears · **O**bserves · **R**eacts · **U**nderstands · **S**ignals

An open-hardware voice satellite for Home Assistant, built around an ESP32-S3 and an XMOS XU316 audio front end. One board per room, fully native ESPHome. It listens for a wake word, senses the room, talks back through a proper DAC, and can speak infrared to the devices around it.

<p align="center">
  <img src="docs/images/features/overview-board.jpg" alt="Project HORUS board, 3D render" width="760">
</p>

## What it does

HORUS is a small, self-contained room node. The two microphones feed an XMOS XU316 that cleans up the voice (beamforming, echo cancellation, noise suppression) before the ESP32-S3 handles the wake word and talks to Home Assistant. Around that core sit the sensors and outputs that make a room "smart":

| Name | Meaning | Hardware |
|---|---|---|
| **H**ears | Voice input | 2 microphones, XMOS XU316 |
| **O**bserves | Presence, climate, air quality and light | HLK-LD2450 mmWave radar, BME280, SCD41 (CO2), SGP41 (VOC/NOx), VEML3235SL (light) |
| **R**eacts | Light, sound and controls | ARGB LEDs, PCM5102A line-out, rotary encoder, mute button, knock sensor (LIS2DW12) |
| **U**nderstands | Processing | ESP32-S3, Home Assistant, ESPHome |
| **S**ignals | Talking to other devices | IR transmitter and receiver |

## Dashboard card (planned)

A custom Home Assistant dashboard card for HORUS is in development in its own repository, [`Lemaro2211/horus-card`](https://github.com/Lemaro2211/horus-card). It will be installable through HACS. The card is planned to show the LED ring state, the sensor values and graphs, presence and media control, and to let you draw and edit the radar zones. It follows the light and dark mode of your Home Assistant theme. The card is not released yet.

## Features

### Voice and audio
- Two-microphone array with XMOS XU316 voice processing
- Hardware mic-mute button with a dedicated mute header (J702). Muting cuts the power and the clock of the microphones in hardware.
- 3.5 mm line-out (PCM5102A DAC) for soundbars or active speakers
- Rotary encoder with push button for volume and quick actions, connected over JST

### Sensing
- HLK-LD2450 mmWave radar with multi-target and zone tracking
- BME280 for temperature, humidity and air pressure (I2C, address 0x76)
- SCD41 for CO2 (I2C, address 0x62)
- SGP41 for VOC and NOx index (I2C, address 0x59), compensated with the BME280
- VEML3235SL for ambient light (I2C, address 0x10), side-looking at the board edge
- LIS2DW12 accelerometer for knock detection (I2C, address 0x18): a single knock dismisses a timer, notification or answer, a double knock starts the assistant, three knocks turn on a small lamp, four switch the LED effect

### Signals and control
- Infrared transmitter (VSMB10940) and receiver (TSOP75238) to learn and send remote-control codes
- Addressable LEDs (ARGB header, 5 V, data on IO21, up to 1.5 A) with status display and several idle effects, some of them music reactive

### Board and expansion
- 2x6 expansion header: GND, +3.3 V, +5 V, I2C (SDA/SCL) and six free GPIOs (IO1, IO11, IO40, IO41, IO47, IO48)
- UART header for flashing and logs, XMOS JTAG header (2x5)
- USB-C power (fixed 5 V)
- 4-layer board, 100 x 75 mm, black solder mask, mounting holes in all four corners
- Back-side silkscreen with the project logo and a pin map of all connectors

## HORUS in pictures

All pictures and GIFs on this page are renders of the real board files. The firmware part of the functions below is written but has not run on real hardware yet.

### Hears: two microphones and the XMOS voice processor

<img src="docs/images/features/microphones.jpg" alt="Two microphones 70 mm apart in the middle of the board" width="640">

Two microphones sit in the middle of the board, 70 mm apart. The XMOS XU316 removes noise and the echo of the music before the ESP32-S3 gets the voice.

### Mute button

<img src="docs/images/features/mute.jpg" alt="Mute button, flip-flop and LED ring turning red" width="640">

One press mutes the microphones, a second press turns them on again. A flip-flop does this in hardware and cuts the power of the microphones. After power-up HORUS is muted first, and the LED ring is red while it is muted.

### Observes: radar and climate

<img src="docs/images/features/radar-zones.gif" alt="Radar tracking people and zones" width="640">

The HLK-LD2450 tracks up to three people and supports zones such as a sofa or a desk. The BME280 measures temperature, humidity and air pressure, so Home Assistant can heat exactly this room. The SCD41 measures CO2 and the SGP41 a VOC and NOx index, so you can see when a room needs fresh air. The VEML3235SL measures the room light at the edge of the board.

<img src="docs/images/features/sensors.jpg" alt="CO2, VOC and NOx, light and knock sensors on the board" width="640">

### Rotary encoder and volume

<img src="docs/images/features/volume-knob.gif" alt="Rotary encoder changing the volume, shown on the LED ring" width="640">

Turning the knob sets the volume and the LED ring shows it in percent for three seconds. Pressing it starts or pauses the music. A double click switches the LED effect, and while the volume display is visible it picks the colour.

### Reacts: knock

Knock on the case or on the table next to it. A single knock dismisses a running timer, a notification or an answer. A double knock starts the voice assistant, like the wake word. Three knocks turn the LED ring into a small warm white lamp, to see what's on the table. Four knocks switch the LED effect. The LIS2DW12 accelerometer detects the knocks itself; the ESP32-S3 reads its tap flags over I2C. Its interrupt line to IO42 is wired for later use.

### Understands: voice assistant

<img src="docs/images/features/assist-pipeline.jpg" alt="Assist pipeline from microphones to answer" width="640">

The ESP32-S3 detects the wake word itself. Speech recognition, intent and answer run through the Home Assistant Assist pipeline, completely local if you want.

### Signals: infrared

<img src="docs/images/features/infrared.gif" alt="HORUS learns an IR code and switches a TV" width="640">

The TSOP75238 receiver learns the codes of your remote controls, and the VSMB10940 IR LED sends them again. Home Assistant can then switch a TV or an air conditioner without an extra device.

### Music: line-out

<img src="docs/images/features/audio-out.jpg" alt="PCM5102A line-out to a soundbar" width="640">

The PCM5102A DAC plays music on the 3.5 mm jack, for example to a soundbar. Music Assistant can stream straight to it, and announcements lower the music.

### Connectors and power

<table>
  <tr>
    <td><img src="docs/images/features/connectors.jpg" alt="Latched JST-XH connectors" width="400"></td>
    <td><img src="docs/images/features/power.jpg" alt="Power supply with regulators" width="400"></td>
  </tr>
  <tr>
    <td>Radar, encoder, LED ring and mute button use latched JST-XH connectors. There is also a UART header and a 2x6 expansion header.</td>
    <td>USB-C with a fixed 5 V (CH224A) and ESD protection. Regulators make 3.3 V, 1.8 V and 0.9 V. The LED connector delivers up to 1.5 A.</td>
  </tr>
</table>

### Board

<table>
  <tr>
    <td><img src="docs/images/features/back-side.jpg" alt="Board, all four copper layers" width="400"></td>
    <td><img src="docs/images/features/esp32.jpg" alt="ESP32-S3-WROOM-1-N16R8 module" width="400"></td>
  </tr>
  <tr>
    <td>4 layers, 100 x 75 mm. The back-side silkscreen shows the pin map of all connectors.</td>
    <td>ESP32-S3-WROOM-1-N16R8 with 16 MB flash and 8 MB PSRAM.</td>
  </tr>
</table>

## LED ring effects

The ring has 16 ARGB LEDs. A double click on the knob or four knocks switch the idle effect, and the choice survives a reboot. The effects can also be set from Home Assistant (`LED effect`, brightness and night mode are entities). The GIFs show the effects as they look on the ring.

### Idle effects

| Effect | What it does | Preview |
|---|---|---|
| Solid | One colour. Hue and saturation are set from Home Assistant. | <img src="docs/images/led/solid.gif" width="140" alt="Solid"> |
| Color fade | The whole ring runs slowly through all colours, about 30 s per cycle. | <img src="docs/images/led/color-fade.gif" width="140" alt="Color fade"> |
| Breathing | A warm glow that gets brighter and dimmer, 5 s per breath. | <img src="docs/images/led/breathing.gif" width="140" alt="Breathing"> |
| Rotating gradient | A rainbow that turns around the ring, about 15 s per turn. | <img src="docs/images/led/rotating-gradient.gif" width="140" alt="Rotating gradient"> |
| Level meter | Music reactive. The volume of the music fills the ring in green, yellow and red. | <img src="docs/images/led/level-meter.gif" width="140" alt="Level meter"> |
| Spectrum | Music reactive. Eight frequency bands, bass in red to treble in blue, mirrored on both halves. | <img src="docs/images/led/spectrum.gif" width="140" alt="Spectrum"> |
| WLED | Another program (WLED or compatible software) sends the pixels over UDP, port 21324. | <img src="docs/images/led/wled.gif" width="140" alt="WLED"> |

### Status display

| State | What it looks like | Preview |
|---|---|---|
| Listening | Calm pulse, 1 s per pulse. | <img src="docs/images/led/listening.gif" width="140" alt="Listening"> |
| Thinking | A small light runs back and forth. | <img src="docs/images/led/thinking.gif" width="140" alt="Thinking"> |
| Replying | Faster pulse, 0.5 s per pulse. | <img src="docs/images/led/replying.gif" width="140" alt="Replying"> |

The ring also adapts to the room. With the VEML3235SL light sensor it gets dimmer in a dark room, switches to night mode by itself after the room has been dark for 2 minutes, and shows the idle effect only while the radar sees someone. All three can be switched off in Home Assistant. Three knocks turn the ring into a warm white lamp, to see what's on the table; it turns itself off after 5 minutes.

There are also states for errors (blinking), timers, notifications, the volume bar, colour picking and a lost connection. The ESPHome code for all of them is in [`firmware/esphome/horus.yaml`](firmware/esphome/horus.yaml). The ring is limited to 1.5 A in the firmware, so the connector is never overloaded.

## Hardware overview

| Block | Part | Notes |
|---|---|---|
| Main MCU | ESP32-S3-WROOM-1-N16R8 | Wi-Fi, BLE, ESPHome. 16 MB flash, 8 MB octal PSRAM |
| Audio front end | XMOS XU316 | Voice processing for the mic array |
| DAC | PCM5102A | Line-out on a 3.5 mm jack |
| Power input | CH224A | USB-C, fixed 5 V |
| Presence | HLK-LD2450 | mmWave, UART, powered from 5 V |
| Climate | Bosch BME280 | Temperature, humidity, pressure |
| CO2 | Sensirion SCD41 | Photoacoustic CO2, I2C 0x62 |
| Air quality | Sensirion SGP41 | VOC and NOx index, I2C 0x59 |
| Light | Vishay VEML3235SL | Ambient light, side-looking, I2C 0x10 |
| Knock | ST LIS2DW12 | Accelerometer with tap detection, I2C 0x18, INT1 on IO42 |
| IR | VSMB10940 / TSOP75238 | Send and receive |

## Connectors and pins

| Ref | Function | Signals |
|---|---|---|
| J201 | UART | TX IO43, RX IO44, GND |
| J202 | Rotary encoder (JST) | A IO5, B IO16, SW IO2, GND |
| J203 | Expansion header 2x6 | 1 GND, 2 +3.3 V, 3 +5 V, 4 SDA IO8, 5 SCL IO9, 6 IO1, 7 IO40, 8 IO41, 9 IO47, 10 IO48, 11 IO11, 12 GND |
| J301 | USB-C | Power |
| J401 | Radar (LD2450) | +5 V, GND, RX IO18, TX IO17 |
| J601 | 3.5 mm audio jack | Line-out |
| J701 | XMOS JTAG | 2x5 header, see [Flashing the XMOS](#flashing-the-xmos-xu316) |
| J702 | Mute | JST |
| LED501 | ARGB LEDs | +5 V, DATA IO21, GND. 1.5 A max |

Other GPIOs: IR LED IO38, IR receiver IO39, knock interrupt IO42. The same pin map is printed on the back of the board. The full pin map with all net names is in [`firmware/README.md`](firmware/README.md#pin-map-esp32-s3-wroom-1).

## Firmware

The firmware has two parts, both described in [`firmware/README.md`](firmware/README.md):

- **ESP32-S3:** an [ESPHome](https://esphome.io/) configuration ([`firmware/esphome/horus.yaml`](firmware/esphome/horus.yaml)) with wake word, voice assistant, media player, timers, presence radar, climate and air quality sensors, knock detection and IR.
- **XMOS XU316:** firmware built on the Home Assistant Voice PE firmware, with HORUS board support ([`firmware/xmos/`](firmware/xmos/)).

The LED ring shows what the assistant is doing (listening, thinking, replying, error, timers, no connection) and has idle effects: colour fade, breathing, rotating gradient, level meter, spectrum and a WLED receiver. The knob sets the volume and can also pick the colour of the volume bar.

> Both parts compile (ESPHome validates, GitHub Actions builds the XMOS firmware), but **nothing has been tested on real hardware yet**.

## Case

HORUS has a 3D-printable case, designed in [SolidCraft](https://github.com/tangency-labs/solidcraft). It has three parts (top part, bottom plate, TPU foot) and an optional adapter for the radar plus a knob for the rotary encoder.

Everything about the case (parts list, screws and inserts, print settings, radar adapter, cross-sections) is in the [case README](hardware/case/README.md). The source file is [`hardware/case/HORUS_CASE.sc`](hardware/case/HORUS_CASE.sc), the board STEP model is [`hardware/Board_STEP/ha-voice-satellite.step`](hardware/Board_STEP/ha-voice-satellite.step).

## Flashing

### Flashing the ESP32-S3

1. Connect a USB-UART adapter to J201 (TX IO43, RX IO44, GND).
2. Hold the board in boot mode (IO0 low) while powering it up.
3. Flash with ESPHome, either from the Home Assistant ESPHome add-on or with `esphome run firmware/esphome/horus.yaml`. Set up `secrets.yaml` first, see [`firmware/esphome/README.md`](firmware/esphome/README.md).

After the first flash, updates can go over the air.

### Flashing the XMOS XU316

The QSPI flash (U701) of the XMOS is empty on a new board. The first flash goes over the JTAG header **J701** with an XMOS xTAG adapter, or directly into the flash chip with a CH341A and an SOIC-8 clip. Details, the J701 pinout and the build instructions are in [`firmware/xmos/README.md`](firmware/xmos/README.md#flashing). After that, ESPHome can update the XMOS over I2C.

## Repository layout

| Folder | Contents | License |
|---|---|---|
| `hardware/kicad/` | KiCad schematic and PCB | CC BY-NC-SA 4.0 |
| `hardware/gerber/` | Fabrication files (added when the board is final) | CC BY-NC-SA 4.0 |
| `hardware/bom/` | Bill of materials (`ha-voice-satellite.csv`) | CC BY-NC-SA 4.0 |
| `hardware/case/` | 3D-printable case | CC BY 4.0 |
| `docs/` | Documentation, images, GIFs and the board STEP model | CC BY-NC-SA 4.0 |
| `firmware/esphome/` | ESPHome configuration | MIT |
| `firmware/xmos/` | XMOS XU316 firmware (Voice PE based) | XMOS Public Licence |

## Getting started

1. Get the PCB made from the files in `hardware/gerber/` (once they are published) and order the parts from the BOM in `hardware/bom/`.
2. Print the case from `hardware/case/`. The case README lists the screws and inserts you need.
3. Flash the XMOS first, then the ESP32-S3, see [Flashing](#flashing).
4. Add the device to Home Assistant and set up your voice assistant.

## Status

Work in progress. The schematic and the board layout are current and ready for the first prototypes. Firmware support for the individual parts is being added step by step, and none of it has run on real hardware yet. Issues and pull requests are welcome, see [`CONTRIBUTING.md`](CONTRIBUTING.md). Please also read the [Code of Conduct](CODE_OF_CONDUCT.md), the [security policy](SECURITY.md) and the [accessibility notes](ACCESSIBILITY.md).

## License

- **Firmware** (`firmware/`): [MIT](firmware/LICENSE). Use it however you like. The folder `firmware/xmos/` is derived from XMOS and Nabu Casa code and uses the XMOS Public Licence, see [`firmware/xmos/README.md`](firmware/xmos/README.md#license).
- **Case** (`hardware/case/`): [CC BY 4.0](hardware/case/LICENSE). Free to use, modify and sell with credit.
- **Hardware and documentation** (everything else): [CC BY-NC-SA 4.0](LICENSE-HARDWARE). You may build, modify and share the board for non-commercial purposes, as long as you credit the original and share your changes under the same license. **Selling boards or kits based on this design is not permitted.**

For commercial licensing, please get in touch.

© 2026 Project-HORUS
