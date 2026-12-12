# XMOS XU316 Firmware

Firmware and configuration for the XMOS XU316 audio front end (U802) on the HORUS board.

> **Status: not available yet.** There is no XMOS firmware in this folder so far. Build and flashing instructions will be added once the firmware exists and has been tested on a real board.

## Flashing

The XU316 is flashed over the **JTAG header J801** (2x5). The firmware is stored in the QSPI flash next to the chip.

| Pin | Signal | Pin | Signal |
|---|---|---|---|
| 1 | `RST_N` | 2 | GND |
| 3 | `TDI` | 4 | +5 V |
| 5 | `TDO` | 6 | +1.8 V |
| 7 | `TCK` | 8 | `TMS` |
| 9 | not connected | 10 | GND |

> Pin 4 carries +5 V and pin 6 +1.8 V. Check the pinout of your JTAG adapter before you connect it.

The detailed steps (adapter, tools, commands) will follow here.

## See also

- [`../README.md`](../README.md): pin map of the ESP32-S3 and what the XMOS firmware has to provide
- [XMOS XTC Tools](https://www.xmos.com/software-tools/)
