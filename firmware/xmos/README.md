# XMOS XU316 Firmware

Firmware for the XMOS XU316 audio front end (U802) on the HORUS board.

> **Status: not built or tested yet.** The sources are ready, and the build script's fetch and patch steps have been tested. The firmware itself has not been compiled here, because that needs the XMOS XTC tools. The GitHub Actions workflow [`xmos-firmware.yml`](../../.github/workflows/xmos-firmware.yml) compiles it on every push.

## What it is

HORUS uses the XMOS pin-out of the [Home Assistant Voice PE](https://github.com/esphome/home-assistant-voice-pe) almost one-to-one (compared pin by pin against the Voice PE KiCad files). So instead of writing a voice pipeline from scratch, this folder takes the Voice PE XU316 firmware ([esphome/voice-kit-xmos-firmware](https://github.com/esphome/voice-kit-xmos-firmware), based on the XMOS XCORE-VOICE "FFVA" reference design) at a pinned commit and adds the HORUS changes on top:

| File | Contents |
|---|---|
| [`build.sh`](build.sh) | Fetches upstream at the pinned commit, applies the HORUS changes, builds |
| [`VERSION`](VERSION) | HORUS XMOS firmware version |
| [`bsp/HORUS/HORUS.xn`](bsp/HORUS/HORUS.xn) | Board description: port map, annotated with HORUS net names and U802 pins |
| [`bsp/HORUS/HORUS.cmake`](bsp/HORUS/HORUS.cmake) | Board support target |
| [`bsp/ffva_int_horus.cmake`](bsp/ffva_int_horus.cmake) | HORUS build targets |
| [`patches/`](patches/) | Source changes to upstream (DAC passthrough, build hooks). Patches in subfolders apply inside that submodule, e.g. `patches/modules/rtos/`. |

The board code (`platform/`) is the Voice PE one, unchanged. `build.sh` copies it from upstream.

## What the firmware does

| | |
|---|---|
| Microphones | 2 PDM mics (MK801/MK802) on one data line, 3.072 MHz PDM clock, 16 kHz pipeline |
| Voice processing | Echo cancellation (AEC), interference canceller (IC), noise suppression (NS), automatic gain control (AGC) |
| Echo reference | The playback the ESP sends, downsampled to 16 kHz, so the AEC removes HORUS's own music |
| I2S bus 1 (tile 1) | XU316 is master, 48 kHz, 32 bit stereo. Receives playback from the ESP (`I2S_DIN_SEC`, X1D00) and **forwards it to the PCM5102A** (`I2S_DAC_DIN`, X1D34) |
| I2S bus 2 (tile 0) | XU316 is master, 16 kHz, 32 bit stereo. Sends processed audio to the ESP (`I2S2_DATA`, X0D11): left = channel 0, right = channel 1 |
| Channel stages | What channel 0/1 carry (raw mic, AEC, IC, NS or AGC) is set from ESPHome. HORUS uses AGC on channel 0 (speech recognition) and NS on channel 1 (wake word), like the Voice PE. |
| DAC soft mute | `RST_DAC` (X0D32 → PCM5102A XSMT) is released once audio is running |
| I2C | Slave at address **0x42** on the shared bus: control, version and firmware update (DFU) from the ESP |
| Mute | Handled in hardware (U805 gates the mic data and clock), nothing to do in firmware |

### Changes compared to the Voice PE firmware

1. **DAC passthrough.** On the Voice PE the ESP feeds the codec directly. On HORUS the PCM5102A only gets data from the XU316. The patch copies every playback frame received on X1D00 to X1D34 (one frame, 21 µs, of delay).
2. **USB off.** The XU316 USB pins are not connected on HORUS (and X1D09, the Voice PE's VBUS sense, is tied to GND), so USB DFU is disabled. Updates go over I2C instead.
3. **XTC 15.3 support.** The pinned Voice PE code was written for XTC 15.2. Two small XMOS fixes are backported as submodule patches:
   - [`patches/modules/rtos/`](patches/modules/rtos/): no longer uses an internal toolchain macro that 15.3 removed (xmos/fwk_rtos commit 180633d4).
   - [`patches/modules/io/modules/mic_array/`](patches/modules/io/modules/mic_array/): includes `platform.h`, which 15.3 no longer adds implicitly (xmos/lib_mic_array commit 12152c6).

## Audio master clock

I2S bus 2 runs on tile 0, and as I2S master it needs the 24.576 MHz audio master clock. On the xcore.ai the application PLL that makes this clock only comes out on X1D11, which belongs to tile 1. Like the Voice PE (R146), HORUS connects **U802 pin 14 (X1D11, net `XMOS_MCLK`) to pin 43 (X0D36, net `XMOS_MCLK2`)** through the 0 Ω resistor **R823**, and the firmware uses X0D36 as `PORT_MCLK2_IN_OUT` on tile 0.

**Do not leave this resistor off.** Without it bus 2 gets no clock and the ESP gets no microphone audio. Playback still works, because bus 1 runs on tile 1. The resistor is there so the link can be opened while debugging and the clock can be probed on its pads.


## Building

### GitHub Actions (no XMOS account needed)

The workflow builds in the public XMOS builder image `ghcr.io/xmos/xcore_builder` on every push that touches `firmware/xmos/`. The binaries are attached to the run as the artifact `horus-xmos-firmware`.

To publish a release, set [`VERSION`](VERSION), then push a matching tag:

```bash
git tag xmos-v0.1.0 && git push origin xmos-v0.1.0
```

### Locally

1. Install the [XMOS XTC tools](https://www.xmos.com/software-tools/) 15.2 or newer (needs a free XMOS account) and `source .../XTC/15.x.x/SetEnv`.
2. Install `cmake` 3.21+ and the libusb development package (`libusb-1.0-0-dev` on Debian/Ubuntu).
3. Run `firmware/xmos/build.sh` from the repository root.

Output in `firmware/xmos/out/`:

| File | Use |
|---|---|
| `horus_xmos_<version>.xe` | First flash over JTAG |
| `horus_xmos_<version>_upgrade.bin` (+ `.md5`) | Updates from ESPHome over I2C |
| `horus_xmos_<version>_data_partition.bin` | Data partition (not needed by HORUS at runtime) |

`build.sh --prepare-only` only fetches and patches the sources (into `firmware/xmos/build/src`). This works without the XTC tools and is handy for reading the code.

## Flashing

The QSPI flash (U801) is empty on a new board, so the first flash has to go over **JTAG (J801)** with an XMOS xTAG adapter:

```bash
xflash --factory firmware/xmos/out/horus_xmos_0.1.0.xe
```

| Pin | Signal | Pin | Signal |
|---|---|---|---|
| 1 | `RST_N` | 2 | GND |
| 3 | `TDI` | 4 | +5 V |
| 5 | `TDO` | 6 | +1.8 V |
| 7 | `TCK` | 8 | `TMS` |
| 9 | not connected | 10 | GND |

> Pin 4 carries +5 V and pin 6 +1.8 V. Check the pinout of your JTAG adapter before you connect it.

Without an xTAG, the flash can also be written directly with a CH341A and an SOIC-8 clip. Create a raw flash image with `xflash --factory <file>.xe -o horus_flash.bin` (check `xflash --help` for your tools version). Hold the XU316 in reset while doing this, so it doesn't drive the flash: connect J801 pin 1 (`RST_N`) to pin 2 (GND).

After that, ESPHome can update the firmware over I2C. Take the URL and MD5 of the `_upgrade.bin` from the GitHub release and fill in the `firmware:` block under `voice_kit:` in [`../esphome/horus.yaml`](../esphome/horus.yaml).

## License

The files in this folder are derived from XMOS and Nabu Casa code and are under the **XMOS Public Licence: Version 1** (see `LICENSE.rst` in the upstream repository, copied into `out/` by the build). They are **not** covered by the MIT license of the rest of `firmware/`. The XMOS Public Licence allows use and redistribution only on XMOS devices.
