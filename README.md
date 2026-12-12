# Project HORUS

**H**ears · **O**bserves · **R**eacts · **U**nderstands · **S**ignals

An open-hardware voice satellite for Home Assistant, built around an ESP32-S3 and an XMOS XU316 audio front end. One board per room, fully native ESPHome. It listens for a wake word, senses the room, talks back through a proper DAC, and can speak infrared and 433 MHz radio to the devices around it.

<p align="center">
  <a href="https://lemaro2211.github.io/Project-HORUS/docs/video/">
    <img src="docs/images/video-poster.jpg" alt="Project HORUS info video" width="800">
  </a>
  <br>
  <b><a href="https://lemaro2211.github.io/Project-HORUS/docs/video/">▶ Watch the info video</a></b> · 5:34 min · with narration and subtitles
  <br>
  <sub>Download: <a href="docs/video/project-horus.mp4">MP4</a> · <a href="docs/video/index.html">interactive HTML version</a></sub>
</p>

## What it does

HORUS is a small, self-contained room node. The two microphones feed an XMOS XU316 that cleans up the voice (beamforming, echo cancellation, noise suppression) before the ESP32-S3 handles the wake word and talks to Home Assistant. Around that core sit the sensors and outputs that make a room "smart":

| Name | Meaning | Hardware |
|---|---|---|
| **H**ears | Voice input | 2 microphones, XMOS XU316 |
| **O**bserves | Presence and climate | HLK-LD2450 mmWave radar, BME280 |
| **R**eacts | Light, sound and controls | ARGB LEDs, PCM5102A line-out, rotary encoder, mute button |
| **U**nderstands | Processing | ESP32-S3, Home Assistant, ESPHome |
| **S**ignals | Talking to other devices | IR transmitter and receiver, 433 MHz CC1101 radio |

## Features

### Voice and audio
- Two-microphone array with XMOS XU316 voice processing
- Hardware mic-mute button with a dedicated mute header (J802)
- 3.5 mm line-out (PCM5102A DAC) for soundbars or active speakers
- Rotary encoder with push button for volume and quick actions, connected over JST

### Sensing
- HLK-LD2450 mmWave radar with multi-target and zone tracking
- BME280 for temperature, humidity and air pressure (I2C, address 0x76)

### Signals and control
- **433 MHz radio (CC1101 transceiver) for sending and receiving**, with a U.FL connector for an external antenna
- Infrared transmitter (VSMB10940) and receiver (TSOP75238) to learn and send remote-control codes
- Addressable LEDs (ARGB header, 5 V, data on IO21)

### Board and expansion
- 2x3 expansion header: GND, +3.3 V, +5 V, I2C (SDA/SCL) and one free GPIO
- UART header for flashing and logs, XMOS JTAG header (2x5)
- USB-C power (fixed 5 V)
- 4-layer board, 100 x 75 mm, black solder mask, mounting holes in all four corners
- Back-side silkscreen with the project logo and a pin map of all connectors

## Hardware overview

| Block | Part | Notes |
|---|---|---|
| Main MCU | ESP32-S3-WROOM-1 | Wi-Fi, BLE, ESPHome |
| Audio front end | XMOS XU316 | Voice processing for the mic array |
| DAC | PCM5102A | Line-out on a 3.5 mm jack |
| Power input | CH224A | USB-C, fixed 5 V |
| Radio | TI CC1101 | 433 MHz, SPI, U.FL antenna |
| Presence | HLK-LD2450 | mmWave, UART, powered from 5 V |
| Climate | Bosch BME280 | Temperature, humidity, pressure |
| IR | VSMB10940 / TSOP75238 | Send and receive |

## Connectors and pins

| Ref | Function | Signals |
|---|---|---|
| J201 | UART | TX IO43, RX IO44, GND |
| J202 | Rotary encoder (JST) | A IO5, B IO16, SW IO2, GND |
| J203 | Expansion header 2x3 | 1 GND, 2 +3.3 V, 3 +5 V, 4 SDA IO8, 5 SCL IO9, 6 IO1 |
| J301 | USB-C | Power |
| J401 | U.FL | 433 MHz antenna |
| J501 | Radar (LD2450) | +5 V, GND, RX IO18, TX IO17 |
| J701 | 3.5 mm audio jack | Line-out |
| J801 | XMOS JTAG | 2x5 header |
| J802 | Mute | JST |
| LED601 | ARGB LEDs | +5 V, DATA IO21, GND |

Other GPIOs: IR LED IO38, IR receiver IO39. The same pin map is printed on the back of the board.

## Radio (433 MHz)

The board carries a TI CC1101 sub-GHz transceiver connected to the ESP32-S3 over SPI, with a matching network for the 433 MHz band and a U.FL connector (J401) for an external antenna.

| Signal | GPIO |
|---|---|
| SCK | IO40 |
| MOSI | IO41 |
| MISO | IO42 |
| CS | IO47 |
| GDO0 | IO48 |
| GDO2 | IO11 |

It works half-duplex: it can send and receive, but not both at the same time. Typical uses are 433 MHz sockets, remote controls, weather sensors and similar devices. Check your local rules before transmitting (in the EU the allowed transmit power on 433 MHz is low, around 10 mW ERP). The hardware is ready; the firmware side is still to be added.

## Case

The case is designed in [SolidCraft](https://github.com/tangency-labs/solidcraft). It is 3D-printable and has an opening for the rotary encoder, the mute button and the antenna.

- Source file: [`hardware/case/HORUS_CASE.sc`](hardware/case/HORUS_CASE.sc)
- Board STEP model: [`hardware/Board_STEP/ha-voice-satellite.step`](hardware/Board_STEP/ha-voice-satellite.step)

## Repository layout

| Folder | Contents | License |
|---|---|---|
| `hardware/kicad/` | KiCad schematic and PCB | CC BY-NC-SA 4.0 |
| `hardware/gerber/` | Fabrication files | CC BY-NC-SA 4.0 |
| `hardware/bom/` | Bill of materials | CC BY-NC-SA 4.0 |
| `hardware/case/` | 3D-printable case | CC BY 4.0 |
| `docs/` | Documentation, images and info video | CC BY-NC-SA 4.0 |
| `firmware/esphome/` | ESPHome configuration | MIT |

## Getting started

1. Order the PCB from the files in `hardware/gerber/` and the parts from `hardware/bom/`.
2. Print the case from `hardware/case/`.
3. Flash the ESPHome configuration from `firmware/esphome/` over the UART header (J201).
4. Add the device to Home Assistant and set up your voice assistant.

## Status

Work in progress. The board design is current; firmware support for individual parts, such as the 433 MHz radio, is being added step by step. Issues and pull requests are welcome.

## License

- **Firmware** (`firmware/`): [MIT](firmware/LICENSE). Use it however you like.
- **Case** (`hardware/case/`): [CC BY 4.0](hardware/case/LICENSE). Free to use, modify and sell with credit.
- **Hardware and documentation** (everything else): [CC BY-NC-SA 4.0](LICENSE-HARDWARE). You may build, modify and share the board for non-commercial purposes, as long as you credit the original and share your changes under the same license. **Selling boards or kits based on this design is not permitted.**

For commercial licensing, please get in touch.

© 2026 Project-HORUS
