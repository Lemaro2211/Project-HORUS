# HORUS Firmware

Firmware for the HORUS voice satellite. It has two parts:

- **ESP32-S3:** runs [ESPHome](https://esphome.io/) and connects to Home Assistant natively.
- **XMOS XU316:** the audio front end. It cleans up the voice from the two microphones (beamforming, echo cancellation, noise suppression) and passes it to the ESP32-S3.

> **Status:** both parts exist but are untested on hardware. The ESPHome configuration [`esphome/horus.yaml`](esphome/horus.yaml) covers all features below and validates with ESPHome 2026.11. The XMOS firmware in [`xmos/`](xmos/) is built on the Home Assistant Voice PE firmware and is compiled by GitHub Actions.


## Folders

| Path | Contents |
|---|---|
| [`esphome/`](esphome/) | ESPHome configuration for the ESP32-S3 |
| [`xmos/`](xmos/) | Firmware for the XMOS XU316 (Voice PE firmware + HORUS board support) |
| [`homeassistant/`](homeassistant/) | Home Assistant package: notification colours per type and the `horus_notify` script |
| [`LICENSE`](LICENSE) | MIT license for everything in this folder except `xmos/` |

## Features

| Feature | Hardware | ESPHome component | Status |
|---|---|---|---|
| Wake word | ESP32-S3 | [`micro_wake_word`](https://esphome.io/components/micro_wake_word/) | Configured, untested |
| Voice assistant | ESP32-S3 + XMOS XU316 | [`voice_assistant`](https://esphome.io/components/voice_assistant/), [`i2s_audio`](https://esphome.io/components/i2s_audio/) | Configured, untested |
| Microphones | 2 mics via XMOS XU316 | [`microphone` (i2s_audio)](https://esphome.io/components/microphone/i2s_audio/) | Configured, untested |
| Audio output | PCM5102A line-out | [`speaker` (i2s_audio)](https://esphome.io/components/speaker/i2s_audio/), [`media_player` (speaker)](https://esphome.io/components/media_player/speaker/) | Configured, untested |
| Mic mute | Mute button + flip-flop | [`binary_sensor` (gpio)](https://esphome.io/components/binary_sensor/gpio/) | Configured, untested |
| Rotary encoder | EC11 with push button | [`rotary_encoder`](https://esphome.io/components/sensor/rotary_encoder/), [`binary_sensor` (gpio)](https://esphome.io/components/binary_sensor/gpio/) | Configured, untested |
| Presence | HLK-LD2450 mmWave radar | [`ld2450`](https://esphome.io/components/sensor/ld2450/), [`uart`](https://esphome.io/components/uart/) | Configured, untested |
| Climate | BME280 | [`bme280`](https://esphome.io/components/sensor/bme280/), [`i2c`](https://esphome.io/components/i2c/) | Configured, untested |
| LEDs | ARGB strip, 5 V | [`esp32_rmt_led_strip`](https://esphome.io/components/light/esp32_rmt_led_strip/) | Configured, untested |
| Infrared send | VSMB10940 | [`remote_transmitter`](https://esphome.io/components/remote_transmitter/) | Configured, untested |
| Infrared receive | TSOP75238 | [`remote_receiver`](https://esphome.io/components/remote_receiver/), IR learn mode | Configured, untested |
| CO2 | SCD41 | [`scd4x`](https://esphome.io/components/sensor/scd4x/) | Configured, untested |
| VOC / NOx index | SGP41 | [`sgp4x`](https://esphome.io/components/sensor/sgp4x/) | Configured, untested |
| Ambient light | VEML3235SL | [`veml3235`](https://esphome.io/components/sensor/veml3235/) | Configured, untested |
| Knock detection | LIS2DW12 | [`lis2dw12`](https://esphome.io/components/sensor/lis2dw12/) (tap events) | Configured, untested |

## Pin map (ESP32-S3-WROOM-1)

All pins taken from the KiCad schematic in [`../hardware/kicad/`](../hardware/kicad/). Net names match the schematic.

### Audio (XMOS XU316 and PCM5102A)

| Net | GPIO | Connected to | Notes |
|---|---|---|---|
| `I2S_BCLK` | IO6 | XMOS, PCM5102A | I2S bus 1, bit clock |
| `I2S_LRCK` | IO7 | XMOS, PCM5102A | I2S bus 1, word select |
| `I2S_DIN_SEC` | IO10 | XMOS | I2S bus 1, data line between ESP and XMOS |
| `I2S2_BCLK` | IO13 | XMOS | I2S bus 2, bit clock |
| `I2S2_LRCLK` | IO14 | XMOS | I2S bus 2, word select |
| `I2S2_DATA` | IO15 | XMOS | I2S bus 2, data |
| `XU316_RST` | IO12 | XMOS reset | Drives Q701. IO12 high = XMOS held in reset |

The PCM5102A gets its data line (`I2S_DAC_DIN`) and reset (`RST_DAC`) from the XMOS, not from the ESP. Audio output therefore goes through the XMOS. Bus 1 carries playback (ESP → XMOS, forwarded to the PCM5102A) and bus 2 the processed microphones (XMOS → ESP), with the XMOS as clock master on both. See [`esphome/README.md`](esphome/README.md#i2s-contract-with-the-xmos-firmware). The 0 Ω resistor R704 between U702 pin 14 (X1D11, app PLL clock out) and pin 43 (X0D36) brings the audio master clock to tile 0, which runs bus 2. See [`xmos/README.md`](xmos/README.md#audio-master-clock).

### Mute

| Net | GPIO | Notes |
|---|---|---|
| `ESP_MUTE_DET` | IO4 | Reads the mute state. The mute button (J702) toggles a 74LVC1G74 flip-flop that switches the mics off in hardware; the ESP only detects it. Needs the internal pull-up, high = muted. |

### Controls

| Net | GPIO | Connector | Notes |
|---|---|---|---|
| `ENC_A` | IO5 | J202 | Encoder A |
| `ENC_B` | IO16 | J202 | Encoder B |
| `ENC_SW` | IO2 | J202 | Encoder push button |

### Sensors

| Net | GPIO | Connector | Notes |
|---|---|---|---|
| `I2C_SDA` | IO8 | J203 pin 4 | Shared I2C bus, 100 kHz: VEML3235SL (0x10), LIS2DW12 (0x18), XMOS (0x42), SGP41 (0x59), SCD41 (0x62), BME280 (0x76), expansion header. 4.7 kΩ pull-ups on the board. |
| `I2C_SCL` | IO9 | J203 pin 5 | |
| `RADAR_TX` | IO17 | J401 | UART to the LD2450 |
| `RADAR_RX` | IO18 | J401 | UART from the LD2450 |
| `KNOCK_INT` | IO42 | | INT1 of the LIS2DW12. Wired, but not used by the firmware: ESPHome reads the tap flags over I2C. |

### Light and infrared

| Net | GPIO | Connector | Notes |
|---|---|---|---|
| `LED_DATA` | IO21 | LED501 | ARGB data, LEDs powered from 5 V |
| `IR_Send` | IO38 | | IR LED (VSMB10940) |
| `IR_Receive` | IO39 | | IR receiver (TSOP75238) |

### System and free pins

| Net | GPIO | Connector | Notes |
|---|---|---|---|
| UART TX | IO43 | J201 | Flashing and logs |
| UART RX | IO44 | J201 | Flashing and logs |
| `USB_D-` / `USB_D+` | IO19 / IO20 | J301 | USB-C |
| `IO1` | IO1 | J203 pin 6 | Free GPIO on the expansion header |
| `GPIO40`, `GPIO41`, `GPIO47`, `GPIO48`, `GPIO11` | IO40, IO41, IO47, IO48, IO11 | J203 pins 7–11 | Free GPIOs on the expansion header (formerly the CC1101) |
| | IO0 | | Boot strapping pin |
| — | IO3, IO35, IO36, IO37, IO45, IO46 | | Not connected |

## XMOS firmware

The XU316 runs the Home Assistant Voice PE firmware (XMOS FFVA reference design) with a HORUS board description and two changes: it forwards the playback to the PCM5102A, and USB is off. Details, building and flashing: [`xmos/README.md`](xmos/README.md).

| Item | Details |
|---|---|
| Chip | XMOS XU316-1024-QF60B-C24 (U702) |
| Firmware storage | QSPI flash U701 (`QSPI_CLK`, `QSPI_CS_N`, `QSPI_D0` to `QSPI_D3`) |
| First flash | JTAG header J701, 2x5 (`TCK`, `TMS`, `TDI`, `TDO`, `RST_N`) |
| Updates | From ESPHome over I2C (XU316 at address 0x42) |
| Reset from the ESP | `XU316_RST` on IO12 |

## Flashing the ESP32-S3

1. Connect a USB-UART adapter to J201 (TX IO43, RX IO44, GND).
2. Hold the board in boot mode (IO0 low) while powering it up.
3. Flash with ESPHome, either from the Home Assistant ESPHome add-on or with `esphome run esphome/horus.yaml` (set up `secrets.yaml` first, see [`esphome/README.md`](esphome/README.md)).

After the first flash, updates can go over the air.

## License

Everything in `firmware/` is under the [MIT license](LICENSE), except `firmware/xmos/`, which is derived from XMOS and Nabu Casa code and is under the XMOS Public Licence: Version 1 (see [`xmos/README.md`](xmos/README.md#license)).
