# HORUS Firmware

Firmware for the HORUS voice satellite. It has two parts:

- **ESP32-S3:** runs [ESPHome](https://esphome.io/) and connects to Home Assistant natively.
- **XMOS XU316:** the audio front end. It cleans up the voice from the two microphones (beamforming, echo cancellation, noise suppression) and passes it to the ESP32-S3.

> **Status: no final configuration yet.** There is no finished ESPHome YAML and no XMOS firmware in this repository so far. The board design is current, and the features below are planned. Each one is listed with the ESPHome component it is meant to use and the pins it is wired to, so a configuration can be built against the hardware.

## Folders

| Path | Contents |
|---|---|
| [`esphome/`](esphome/) | ESPHome configuration for the ESP32-S3 (planned) |
| [`xmos/`](xmos/) | Firmware and configuration for the XMOS XU316 (planned) |
| [`LICENSE`](LICENSE) | MIT license for everything in this folder |

## Planned features

| Feature | Hardware | ESPHome component | Status |
|---|---|---|---|
| Wake word | ESP32-S3 | [`micro_wake_word`](https://esphome.io/components/micro_wake_word/) | Planned |
| Voice assistant | ESP32-S3 + XMOS XU316 | [`voice_assistant`](https://esphome.io/components/voice_assistant/), [`i2s_audio`](https://esphome.io/components/i2s_audio/) | Planned |
| Microphones | 2 mics via XMOS XU316 | [`microphone` (i2s_audio)](https://esphome.io/components/microphone/i2s_audio/) | Planned |
| Audio output | PCM5102A line-out | [`speaker` (i2s_audio)](https://esphome.io/components/speaker/i2s_audio/), [`media_player` (speaker)](https://esphome.io/components/media_player/speaker/) | Planned |
| Mic mute | Mute button + flip-flop | [`binary_sensor` (gpio)](https://esphome.io/components/binary_sensor/gpio/) | Planned |
| Rotary encoder | EC11 with push button | [`rotary_encoder`](https://esphome.io/components/sensor/rotary_encoder/), [`binary_sensor` (gpio)](https://esphome.io/components/binary_sensor/gpio/) | Planned |
| Presence | HLK-LD2450 mmWave radar | [`ld2450`](https://esphome.io/components/sensor/ld2450/), [`uart`](https://esphome.io/components/uart/) | Planned |
| Climate | BME280 | [`bme280`](https://esphome.io/components/sensor/bme280/), [`i2c`](https://esphome.io/components/i2c/) | Planned |
| LEDs | ARGB strip, 5 V | [`esp32_rmt_led_strip`](https://esphome.io/components/light/esp32_rmt_led_strip/) | Planned |
| Infrared send | VSMB10940 | [`remote_transmitter`](https://esphome.io/components/remote_transmitter/) | Planned |
| Infrared receive | TSOP75238 | [`remote_receiver`](https://esphome.io/components/remote_receiver/) | Planned |
| 433 MHz radio | TI CC1101 | [`cc1101`](https://esphome.io/components/cc1101/), [`spi`](https://esphome.io/components/spi/) | Planned |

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
| `XU316_RST` | IO12 | XMOS reset | Lets the ESP reset the XMOS |

The PCM5102A gets its data line (`I2S_DAC_DIN`) and reset (`RST_DAC`) from the XMOS, not from the ESP. Audio output therefore goes through the XMOS. Which I2S bus carries which direction is set by the XMOS firmware in [`xmos/`](xmos/), which is still to be written.

### Mute

| Net | GPIO | Notes |
|---|---|---|
| `ESP_MUTE_DET` | IO4 | Reads the mute state. The mute button (J802) toggles a 74LVC1G74 flip-flop that switches the mics off in hardware; the ESP only detects it. |

### Controls

| Net | GPIO | Connector | Notes |
|---|---|---|---|
| `ENC_A` | IO5 | J202 | Encoder A |
| `ENC_B` | IO16 | J202 | Encoder B |
| `ENC_SW` | IO2 | J202 | Encoder push button |

### Sensors

| Net | GPIO | Connector | Notes |
|---|---|---|---|
| `I2C_SDA` | IO8 | J203 pin 4 | Shared I2C bus: BME280 (address 0x76), XMOS, expansion header. 4.7 kΩ pull-ups on the board. |
| `I2C_SCL` | IO9 | J203 pin 5 | |
| `RADAR_TX` | IO17 | J501 | UART to the LD2450 |
| `RADAR_RX` | IO18 | J501 | UART from the LD2450 |

### Light and infrared

| Net | GPIO | Connector | Notes |
|---|---|---|---|
| `LED_DATA` | IO21 | LED601 | ARGB data, LEDs powered from 5 V |
| `IR_Send` | IO38 | | IR LED (VSMB10940) |
| `IR_Receive` | IO39 | | IR receiver (TSOP75238) |

### 433 MHz radio (CC1101)

| Net | GPIO |
|---|---|
| `CC_SCK` | IO40 |
| `CC_MOSI` | IO41 |
| `CC_MISO` | IO42 |
| `CC_CS` | IO47 |
| `CC_GDO0` | IO48 |
| `CC_GDO2` | IO11 |

Check your local rules before transmitting. In the EU the allowed transmit power on 433 MHz is low.

### System and free pins

| Net | GPIO | Connector | Notes |
|---|---|---|---|
| UART TX | IO43 | J201 | Flashing and logs |
| UART RX | IO44 | J201 | Flashing and logs |
| `USB_D-` / `USB_D+` | IO19 / IO20 | J301 | USB-C |
| `IO1` | IO1 | J203 pin 6 | Free GPIO on the expansion header |
| | IO0 | | Boot strapping pin |
| — | IO3, IO35, IO36, IO37, IO45, IO46 | | Not connected |

## XMOS firmware (planned)

The XU316 needs its own firmware. It will live in [`xmos/`](xmos/) and has to define:

- the microphone input (`MIC_CLK`, `MIC_DATA`) and the voice processing
- both I2S buses to the ESP32-S3 and which direction each one carries
- the I2S output to the PCM5102A (`I2S_DAC_DIN`, `RST_DAC`)
- control over the shared I2C bus, if used

Hardware for this part of the board:

| Item | Details |
|---|---|
| Chip | XMOS XU316-1024-QF60B-C24 (U802) |
| Firmware storage | QSPI flash (`QSPI_CLK`, `QSPI_CS_N`, `QSPI_D0` to `QSPI_D3`) |
| Debug and flashing | JTAG header J801, 2x5 (`TCK`, `TMS`, `TDI`, `TDO`, `RST_N`) |
| Reset from the ESP | `XU316_RST` on IO12 |

Tools and references: [XMOS XTC Tools](https://www.xmos.com/software-tools/) for building and flashing. The [Home Assistant Voice Preview Edition firmware](https://github.com/esphome/home-assistant-voice-pe) uses an XU316 the same way and is a useful reference.

## Flashing the ESP32-S3

1. Connect a USB-UART adapter to J201 (TX IO43, RX IO44, GND).
2. Hold the board in boot mode (IO0 low) while powering it up.
3. Flash with ESPHome, either from the Home Assistant ESPHome add-on or with `esphome run <config>.yaml`.

After the first flash, updates can go over the air.

## License

Everything in `firmware/` is under the [MIT license](LICENSE).
