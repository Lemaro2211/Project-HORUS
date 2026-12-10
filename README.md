# Project HORUS

**H**ears · **O**bserves · **R**eacts · **U**nderstands · **S**ignals

An open-hardware voice satellite for Home Assistant, built around an ESP32-S3 and an XMOS XU316 audio front end. One board per room, fully native ESPHome.

<p align="center">
  <a href="https://lemaro2211.github.io/Project-HORUS/docs/video/">
    <img src="docs/images/video-poster.jpg" alt="Project HORUS info video" width="800">
  </a>
  <br>
  <b><a href="https://lemaro2211.github.io/Project-HORUS/docs/video/">▶ Watch the info video</a></b> · 5:34 min · with narration and subtitles
  <br>
  <sub>Download: <a href="docs/video/project-horus.mp4">MP4</a> · <a href="docs/video/index.html">interactive HTML version</a></sub>
</p>

## Features

- Two-microphone array with XMOS XU316 voice processing
- Hardware mic-mute button
- HLK-LD2450 mmWave radar with zone tracking
- BME680 for temperature, humidity, pressure and air quality
- 3.5 mm line-out (PCM5102A DAC) for soundbars or active speakers
- Addressable LEDs
- Rotary encoder for volume
- 2x10 GPIO expansion header (+5V, +3.3V, GND, I2C, free GPIOs)
- USB-C power, 4-layer board, 100 x 75 mm

## Case

A 3D-printable case is included. The editable source is a SolidCraft project, and ready-to-use exports are provided for printing.

- **Editable source (SolidCraft):** [`hardware/case/solidcraft/`](hardware/case/solidcraft/)
- **STEP (for other CAD tools):** [`hardware/case/step/`](hardware/case/step/)
- **Print files (STL / 3MF):** [`hardware/case/print/`](hardware/case/print/)
- **Board 3D model:** [`docs/3d/project-horus.step`](docs/3d/project-horus.step) and [`hardware/kicad/ha-voice-satellite.step`](hardware/kicad/ha-voice-satellite.step)

Details, print settings and the license of the case are in [`hardware/case/README.md`](hardware/case/README.md).

## Repository layout

| Folder | Contents | License |
|---|---|---|
| `hardware/kicad/` | KiCad schematic and PCB | CC BY-NC-SA 4.0 |
| `hardware/gerber/` | Fabrication files (JLCPCB) | CC BY-NC-SA 4.0 |
| `hardware/bom/` | Bill of materials | CC BY-NC-SA 4.0 |
| `hardware/case/` | 3D-printable case: SolidCraft source, STEP, STL/3MF | CC BY 4.0 |
| `docs/` | Documentation, images, 3D model and info video | CC BY-NC-SA 4.0 |
| `firmware/esphome/` | ESPHome configuration | MIT |

## License

- **Firmware** (`firmware/`): [MIT](firmware/LICENSE). Use it however you like.
- **Case** (`hardware/case/`): [CC BY 4.0](hardware/case/LICENSE). Free to use, modify and sell with credit.
- **Hardware and documentation** (everything else): [CC BY-NC-SA 4.0](LICENSE-HARDWARE). You may build, modify and share the board for non-commercial purposes, as long as you credit the original and share your changes under the same license. **Selling boards or kits based on this design is not permitted.**

For commercial licensing, please get in touch.

© 2026 Project-HORUS
