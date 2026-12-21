# HORUS ESPHome configuration

ESPHome configuration for the ESP32-S3 (U201) on the HORUS board.

> **Status: untested on hardware.** [`horus.yaml`](horus.yaml) passes full validation and code generation with ESPHome 2026.11.3, and every pin and polarity was checked against the KiCad netlist. It needs the XMOS firmware from [`../xmos/`](../xmos/) on the XU316.

## Files

| File | Contents |
|---|---|
| [`horus.yaml`](horus.yaml) | Main configuration |
| [`secrets.yaml.example`](secrets.yaml.example) | Template for `secrets.yaml` (Wi-Fi, API key). `secrets.yaml` is ignored by git. |
| [`components/horus_audio_tap/`](components/horus_audio_tap/) | Pass-through speaker that measures the music (level and 8 frequency bands) for the music reactive LED effects |
| [`components/horus_wled/`](components/horus_wled/) | WLED UDP realtime receiver and `wled_udp` light effect for ESP-IDF |

## Getting started

1. Copy `secrets.yaml.example` to `secrets.yaml` and fill it in. Generate the API key with `openssl rand -base64 32`.
2. Adjust the substitutions at the top of `horus.yaml`, especially `led_count`.
3. Flash over J201 the first time (see [`../README.md`](../README.md#flashing-the-esp32-s3)): `esphome run horus.yaml`.
4. Home Assistant discovers the device. Enter the same API key when you add it.

Requires ESPHome 2026.11 or newer (`min_version` in the YAML). The `voice_kit` component is pulled from the [Home Assistant Voice PE repository](https://github.com/esphome/home-assistant-voice-pe) at build time. The two HORUS components in [`components/`](components/) are loaded from this folder.

The GitHub Actions workflow [`esphome-firmware.yml`](../../.github/workflows/esphome-firmware.yml) compiles the configuration on every push that touches this folder.

## What is implemented

| Feature | How |
|---|---|
| Wake word | `micro_wake_word` with `okay_nabu`, `hey_jarvis`, `hey_mycroft` and VAD. Each model gets an on/off switch in Home Assistant. Runs only while Home Assistant is connected and the mics are not muted. Saying the wake word while the assistant is answering cancels the answer. |
| Voice assistant | `voice_assistant` on mic slot 0, replies through the media player, so music is ducked by 20 dB while it talks. |
| Timers | Voice timers ("set a timer for 5 minutes"). When one finishes, HORUS plays the Voice PE timer sound every few seconds and flashes the ring orange until the knob is pressed (at most 15 minutes). |
| Microphones | `i2s_audio` microphone, I2S bus 2, secondary mode, 16 kHz, 32 bit, stereo |
| Audio output | `i2s_audio` speaker on I2S bus 1 → `mixer` → two `resampler`s → `speaker` media player with separate announcement and media pipelines |
| Mic mute | IO4 reads the hardware mute flip-flop. Muting stops the wake word and the assistant and turns the LEDs red. |
| Rotary encoder | Turning changes the volume in 5 % steps and shows the level on the LED ring for 3 s. Press: stop a ringing timer, acknowledge a notification, or stop the assistant while it talks, otherwise play/pause. The press acts 300 ms after release, to tell it apart from a double click. Double click: next LED effect, or, while the volume bar is visible, [pick the volume bar colour](#volume-bar-colour). Hold 1 s: talk to the assistant without the wake word. |
| Presence | LD2450: presence, moving/still target, target counts, per-target X/Y (distance disabled by default), three zones with people count per zone (coordinates and zone mode set from Home Assistant), presence timeout, radar firmware version |
| Climate | BME280 at 0x76: temperature, humidity, pressure (every 30 s) |
| CO2 | SCD41 at 0x62: CO2 every 60 s, with automatic self-calibration and pressure compensation from the BME280. Its own temperature and humidity exist but are hidden by default. Above **CO2 warning** the ring warns, see [CO2 warning](#co2-warning). |
| Air quality | SGP41 at 0x59: VOC index and NOx index, compensated with the BME280 temperature and humidity. The algorithm baseline is saved across reboots. |
| Light | VEML3235SL at 0x10 (side-looking, at the board edge behind the case window): illuminance in lx every 15 s, automatic gain. Correct for the window with the `multiply` filter. |
| Knock | LIS2DW12 at 0x18: 1 knock dismisses a timer, notification or answer, 2 = voice assistant, 3 = lamp, 4 = next LED effect. See [Knock detection](#knock-detection). |
| LEDs | Status display, notifications, night mode, idle effects and a lamp, see [LED ring](#led-ring). Also controllable as a normal light. Limited to 1.5 A (the rating of LED501) with ESPHome's `power_estimation`. |
| Infrared | Receiver dumps all codes to the log, and reports them to Home Assistant in **IR learn mode**. Send with Home Assistant actions for NEC, Samsung, Sony, RC5, RC6, LG, Panasonic and raw. See [Infrared](#infrared). |
| XMOS | `voice_kit` (from the Voice PE): resets the XU316 at boot, selects what the two mic channels carry, shows the XMOS firmware version and can update the XMOS firmware over I2C (address 0x42) |
| Diagnostics | Wi-Fi signal, restart button |

## LED ring

The ring shows one thing at a time. Higher entries interrupt lower ones, and when they end the ring returns to the effect underneath:

| Priority | Shows | Look |
|---|---|---|
| 1 | Microphones muted | Solid red |
| 2 | Timer ringing | Orange flash |
| 3 | No Home Assistant connection | Amber pulse |
| 4 | Voice assistant | Blue pulse = listening, blue scan = thinking, green pulse = replying, red flash = error |
| 5 | Notification | Colour and pattern sent by Home Assistant, see [Notifications](#notifications) |
| 6 | CO2 warning | Yellow breathing = ventilate soon, red pulse = ventilate now, see [CO2 warning](#co2-warning) |
| 7 | Picking the volume bar colour | Dimmed colour wheel with the chosen colour at full brightness |
| 8 | Volume changed | Volume bar for 3 s, in the **Volume color** |
| 9 | Idle effect | Chosen with **LED effect**, also while music plays. Only while someone is in the room, see [Room light and presence](#room-light-and-presence). |

The **lamp** (three knocks, see [Knock detection](#knock-detection)) shows over everything except the timer (2), the voice assistant (4) and notifications (5).

Priorities 1–5 also end colour picking mode; the colour picked so far is kept. In [night mode](#night-mode) everything is dimmed, and [auto brightness](#room-light-and-presence) follows the room light.

Two text sensors tell Home Assistant what the ring shows, for dashboards such as the HORUS card:

| Entity | Values |
|---|---|
| **LED state** | `off`, `idle`, `lamp`, `muted`, `timer`, `no_connection`, `listening`, `thinking`, `replying`, `error`, `notification`, `co2_warning`, `co2_alert`, `color_picking`, `volume` |
| **LED color** | Main colour as `#rrggbb`, for example the notification colour. Empty when the colour changes along the ring (rainbow, music effects, WLED, colour picking). |

Idle effects, selected with the **LED effect** select in Home Assistant, by double clicking the knob or with four knocks. The choice survives a reboot. **LED effect brightness** sets their brightness.

| Effect | What it does |
|---|---|
| Off | Ring stays dark |
| Solid | Whole ring in one colour, no animation. Colour from **Solid color** (hue 0–255, 20 = warm orange) and **Solid saturation** (0–255, 0 = white). |
| Color fade | Whole ring slowly cycles through all colours (about 30 s) |
| Breathing | Warm glow that slowly fades in and out (5 s) |
| Rotating gradient | Rainbow that slowly turns around the ring (about 15 s per turn) |
| Level meter | Music level around the ring, green / yellow / red |
| Spectrum | 8 frequency bands, bass at LED 0, mirrored on both halves |
| WLED | Pixels received from WLED or other software over UDP |

The music effects only react to music from the media player, not to announcements or the microphones. `horus_audio_tap` measures the music before the volume is applied, so the effects look the same at any volume. Without music they stay dark.

### Volume bar colour

The volume bar uses the hue in **Volume color** (0–255 around the colour wheel, 20 = orange). It survives a reboot and can be set in Home Assistant or on the device:

1. Turn the knob, so the volume bar shows.
2. While it is visible, double click. The ring shows the colour wheel, dimmed, with one LED at full brightness at the chosen colour.
3. Turn the knob to move through the colours (32 steps for the full circle, always on multiples of 8, so red = 0 is reachable from any value). The volume does not change in this mode.
4. Press once to keep the colour. The volume bar shows briefly in it.
5. Hold for 1 s to cancel and go back to the previous colour.

After 5 s without turning or pressing, the mode ends and keeps the colour. In this mode a press only confirms the colour: it doesn't stop a timer or pause the music.

### Notifications

Home Assistant can show a notification on the ring, for example for the doorbell or a finished washing machine. It is shown above the volume bar, colour picking and the idle effect, so it is visible while music plays. When it ends, the ring goes back to what it showed before. A new notification replaces the one shown.

To give each type of notification (doorbell, washing machine, door ...) its own colour that you set in Home Assistant, use the package in [`../homeassistant/`](../homeassistant/): it adds colour sliders per type and a `script.horus_notify` that only needs the type.

The device action behind it is `esphome.horus_notify_led`. ESPHome actions have no optional fields, so give all four:

| Field | Values |
|---|---|
| `hue` | 0–255, same scale as **Volume color** (0 = red, 85 = green, 170 = blue) |
| `saturation` | 0–255, 255 = full colour, 0 = white |
| `pattern` | `pulse` (1.5 s), `blink` (0.5 s on, 0.5 s off) or `solid`. Anything else is treated as `pulse`. |
| `duration` | Seconds. `0` = until the knob is pressed, but at most 30 minutes. |

```yaml
action: esphome.horus_notify_led
data:
  hue: 30
  saturation: 255
  pattern: pulse
  duration: 0
```

It ends when:
- the knob is pressed (this press does nothing else, like stopping a ringing timer),
- Home Assistant calls `esphome.horus_clear_notification`,
- or its duration runs out.

A knob press sends the event `esphome.horus_notification_acknowledged` (with `device: horus`), so an automation can react. Home Assistant only receives it if *Allow the device to perform Home Assistant actions* is enabled in the ESPHome device options.

Notifications use 80 % brightness, like a ringing timer, so they can be seen across the room.

### Night mode

| Entity | Default | What it does |
|---|---|---|
| **Night mode** (switch) | off | Turns night mode on or off. Survives a reboot. |
| **Night brightness** (number) | 10 % | While night mode is on, nothing is brighter than this: mute indicator, voice assistant, volume bar, colour picking, notifications and timer. |
| **Idle effects in night mode** (switch) | off | When off, the ring stays dark while idle at night. When on, the idle effect is shown, also limited to **Night brightness**. |

A ringing timer and notifications are never fully dark: at 0 % night brightness they still show at the lowest LED step.

Night mode can switch itself with the room light (**Auto night mode**, see [Room light and presence](#room-light-and-presence)), or from Home Assistant on a schedule. Use one or the other, otherwise they fight. With a schedule, turn **Auto night mode** off and use an automation like this:

```yaml
automation:
  - alias: HORUS night mode
    triggers:
      - trigger: time
        at: "22:30:00"
        id: "on"
      - trigger: time
        at: "07:00:00"
        id: "off"
    actions:
      - action: "switch.turn_{{ trigger.id }}"
        target:
          entity_id: switch.horus_night_mode
```

### CO2 warning

When the CO2 level is too high, the ring tells you to open a window:

| CO2 | Ring |
|---|---|
| From **CO2 warning** (1000 ppm) | Yellow breathing: ventilate soon |
| From **CO2 alert** (1500 ppm) | Red pulse: ventilate now |

- The warning ends 50 ppm below the threshold, so a value around it doesn't make the ring flicker. CO2 is measured every 60 s.
- **A single knock snoozes it** for **CO2 snooze** (30 min). If it gets worse (yellow to red), it comes back right away; once the air is fine again, the snooze is forgotten.
- It only shows while someone is in the room, if **Idle LEDs only when someone is here** is on. In night mode only the red warning shows, dimmed like everything else.
- Mute, timer, assistant and notifications show over it.

| Entity | Default | |
|---|---|---|
| **CO2 warning on LEDs** (switch) | on | Turns the warning on the ring on or off |
| **CO2 warning** (number) | 1000 ppm | Yellow from here |
| **CO2 alert** (number) | 1500 ppm | Red from here |
| **CO2 snooze** (number) | 30 min | How long a knock hides the warning |

The [HORUS card](https://github.com/Lemaro2211/Horus-Card) reads **CO2 warning** and **CO2 alert** for its air quality indicator, so the ring and the card always agree.

### Room light and presence

The light sensor (VEML3235SL) and the radar adapt the ring to the room:

| Entity | Default | What it does |
|---|---|---|
| **Auto brightness** (switch) | on | All LEDs follow the room light: full brightness in a bright room, dimmed in a dark one. Applies to everything, also the timer and notifications. |
| **Auto brightness minimum** (number) | 20 % | Brightness in a dark room, in % of normal |
| **Dark room light** (number) | 5 lx | At or below this the LEDs run at the minimum |
| **Bright room light** (number) | 300 lx | At or above this the LEDs run at full brightness. In between they follow a log scale, like the eye. |
| **Auto night mode** (switch) | on | Switches **Night mode** on after the room has been darker than **Night mode below** for 2 min, and off after it has been brighter than 3× that for 2 min |
| **Night mode below** (number) | 2 lx | Light level for auto night mode |
| **Idle LEDs only when someone is here** (switch) | on | The idle effect only shows while the radar sees someone. Mute, timer, assistant, notifications and the volume bar always show. **Turn this off if no radar is fitted**, otherwise the idle effect never shows. |

How long the idle effect stays on after someone leaves is set with **Presence timeout** (radar). The light level is averaged over 1 min, so a shadow or a passing car doesn't change the LEDs.

To set it up, check **Illuminance** against a lux meter or a phone app first (see the `multiply` filter in `horus.yaml`). Then watch **Illuminance** with the ring off and at full brightness: if it rises much, light from the ring reaches the sensor, and the case needs a better light barrier.

### WLED

ESPHome's own `wled` effect only works with the Arduino framework, and HORUS needs ESP-IDF for the wake word. `horus_wled` receives the WLED UDP realtime protocol on port **21324** instead:

- Supported: WARLS, DRGB, DRGBW and DNRGB packets, including the timeout byte (the ring goes dark when the sender stops).
- Not supported yet: WLED sync / notifier packets (protocol 0, colour and effect sync) and DDP. A WLED device sends its pixels to other devices with DDP (a "virtual" LED output), so mirroring a WLED device directly needs DDP support. Software that speaks the WLED UDP protocol (for example LedFx with a WLED/UDP device set to DRGB or DNRGB) works.
- Setup: select the **WLED** effect, then point the sender at HORUS's IP address, port 21324, 16 LEDs.

## Knock detection

The LIS2DW12 accelerometer detects knocks on the case or on the table next to it.

| Knock | What happens |
|---|---|
| Single knock | Dismisses what is active, in this order: a ringing timer, a notification (counts as acknowledged), the assistant or an answer being played, the CO2 warning (snoozed, see [CO2 warning](#co2-warning)). If nothing is active, nothing happens. Music keeps playing. |
| 2 knocks | Starts the voice assistant, like the wake word (stops it if it is running). Not while muted or without Home Assistant. |
| 3 knocks | Lamp on or off: the ring lights up warm white, to see what's on the table. Turns itself off after **Lamp timeout**. |
| 4 knocks | Next idle LED effect, like a double click on the knob. Turns the lamp off. |
| 5 or more | Only the Home Assistant event |

HORUS acts about 0.7 s after the last knock (the double window plus a little), once it's clear no further knock follows. So a double knock doesn't also dismiss something, three knocks don't also start the assistant, and so on.

The chip itself only detects single and double knocks; the firmware counts them up: a single tap counts one, a double tap counts its second knock. ESPHome ignores a single tap within 0.5 s of the previous one, but the chip pairs knocks 3 and 4 into another double tap, so 4 knocks still add up. Knock evenly and not too fast, about 3 knocks per second or slower; with very fast knocking, 3 can come out as 2. This needs testing on the real board.

The lamp is a warm white ring at **Lamp brightness**. Night mode, auto brightness and presence don't change it. A ringing timer, the voice assistant and notifications still show over it. It's also a **Lamp** switch in Home Assistant.

Every knock sends the Home Assistant event `esphome.horus_knock` with `knock` (`single`, `double`, `triple`, `quadruple` or the number of knocks) and `action`: what it did (`timer`, `notification`, `assistant`, `assistant_start`, `assistant_stop`, `co2`, `lamp_on`, `lamp_off`, the new LED effect, or `none`). Home Assistant only receives it if *Allow the device to perform Home Assistant actions* is enabled in the ESPHome device options.

Independent of that setting, every knock also triggers the event entity **Knock** (`event.horus_knock`). Its state is the time of the last knock and its `event_type` attribute how often was knocked: `single`, `double`, `triple`, `quadruple` or `multi` (5 or more). Unlike the event, it shows up in the history.

| Entity | Default | What it does |
|---|---|---|
| **Knock control** (switch) | on | Turns all knock actions on or off |
| **Lamp** (switch) | off | The lamp, also toggled with three knocks |
| **Lamp brightness** (number) | 60 % | Brightness of the lamp |
| **Lamp timeout** (number) | 5 min | The lamp turns itself off after this, 0 = stays on |
| **Knock threshold** (number) | 562.5 mg | How hard a knock has to be when no audio plays. Lower = more sensitive. Steps of 62.5 mg. |
| **Knock threshold during audio** (number) | 812.5 mg | Used instead while music or an announcement plays, so the speaker doesn't trigger knocks |
| **Knock double window** (number) | 560 ms | Longest gap between two knocks in a row (80 ms steps) |

In addition, knocks are ignored for 1 s after audio starts playing.

The defaults are a starting point, nothing has been tested on hardware yet. Tune them with the case closed:
1. With no audio, knock on the case and on the table next to it. If knocks are missed, lower **Knock threshold**; if bumping or setting things down triggers it, raise it.
2. Play music loud. If knocks show up in the log or as events without knocking, raise **Knock threshold during audio**.
3. If double knocks are often seen as two single knocks, raise **Knock double window**. If 3 or 4 knocks come out as fewer, knock a little slower.

How it works: ESPHome's `lis2dw12` component sets up the chip's built-in tap detection (400 Hz, ±2 g, latched interrupts) and reads the tap flags over I2C every 50 ms, a 2-byte read that uses about 1 % of the bus. The script `knock_apply_settings` writes the threshold and window registers on top of that. The chip's INT1 pin is wired to IO42, but the component doesn't support an interrupt pin, so IO42 stays unused. If polling ever becomes a problem, a custom component could use it.

## Infrared

### Learning codes

1. Turn on **IR learn mode** (switch, turns itself off after 5 minutes).
2. Point the remote at HORUS and press the button once.
3. **Last IR code** shows a summary, e.g. `NEC addr=0x0004 cmd=0x0008`, and Home Assistant receives the event `esphome.horus_ir_received` with all values. The [HORUS card](https://github.com/Lemaro2211/Horus-Card) turns it into a ready ESPHome block.

| Event field | Content |
|---|---|
| `protocol` | `nec`, `samsung`, `sony`, `rc5`, `rc6`, `lg`, `panasonic` or `raw` |
| `summary` | Same as **Last IR code** |
| `address`, `command` | NEC, RC5, RC6, Panasonic: hex strings |
| `data`, `nbits` | Samsung, Sony, LG: hex string and number of bits (Panasonic: `nbits` too) |
| `address_2` | Panasonic, second address byte |
| `raw` | Raw only: timings in µs, `+` IR on, `-` off, separated by commas |
| `carrier_frequency` | Always `38000`: the receiver demodulates, so the carrier can't be measured. 38 kHz fits most remotes. |

Codes a protocol understands are reported as that protocol; only unknown codes come as raw. Holding a button doesn't flood: repeats of the same code within 0.5 s are skipped. The event needs *Allow the device to perform Home Assistant actions* in the ESPHome device options; **Last IR code** works without it. Outside learn mode, codes only go to the log.

An entity state is limited to 255 characters, so **Last IR code** shows raw codes only as `Raw 67 timings`. The full code is in the event.

### Sending

Home Assistant actions (`horus` = device name):

| Action | Fields |
|---|---|
| `esphome.horus_send_ir_nec` | `address`, `command` (numbers) |
| `esphome.horus_send_ir_samsung` | `data` (hex string, e.g. `"0xE0E040BF"`), `nbits` |
| `esphome.horus_send_ir_sony` | `data` (hex string), `nbits` (12, 15 or 20) |
| `esphome.horus_send_ir_rc5` | `address`, `command` |
| `esphome.horus_send_ir_rc6` | `address`, `command` |
| `esphome.horus_send_ir_lg` | `data` (hex string), `nbits` (28 or 32) |
| `esphome.horus_send_ir_panasonic` | `address`, `command` (hex string), `nbits` (48 or 56), `address_2` |
| `esphome.horus_send_ir_raw` | `code` (list of timings), `carrier_frequency` (e.g. 38000) |

Values that can be larger than 31 bits are hex strings, because ESPHome actions only take 32-bit signed numbers.

For a permanent button in Home Assistant, add the code to `horus.yaml` as a template button with `remote_transmitter.transmit_<protocol>` (the HORUS card generates this block) and flash.

## Hardware details used by the config

These come from the netlist, not just the net names:

- **XMOS reset:** IO12 drives the gate of Q701 (BSS138), which pulls `RST_N` low. IO12 **high = XMOS in reset**. R715 (470 k) keeps the XMOS running while the ESP boots. `voice_kit` pulses the reset at boot; it uses the same polarity as on the Voice PE, so no inversion is needed.
- **Mute detect:** `MUTE_ON` high disables the mic buffers U703 (muted). It reaches IO4 through U703 and the Schottky diode D701, which can only pull the pin low. The ESP internal pull-up is required, and IO4 **high = muted**.
- **LED data:** goes through a 74AHCT1G125 (U501, non-inverting) to 5 V and a 470 Ω series resistor.
- **IR LED:** low-side switched by Q501, IO38 high = LED on.
- **IR receiver:** TSOP75238 output, active low.
- **Radar:** J401 pin 1 = 5 V, 2 = GND, 3 = LD2450 TX → IO18, 4 = LD2450 RX ← IO17.
- **BME280:** SDO is tied to GND, so the address is 0x76.
- **RMT:** the S3 has 8 RMT memory blocks of 48 symbols (4 for sending, 4 for receiving). The LED ring and the IR transmitter share the sending ones. The IR receiver uses DMA (`use_dma`), so it can receive codes of up to 1024 timings, enough for air conditioners.
- **I2C bus (IO8/IO9, 100 kHz):** VEML3235SL 0x10, LIS2DW12 0x18 (SA0 to GND), XMOS 0x42, SGP41 0x59, SCD41 0x62, BME280 0x76. No address conflicts.
- **Knock interrupt:** LIS2DW12 INT1 is wired to IO42 (`KNOCK_INT`), push-pull. The firmware does not use it, see [Knock detection](#knock-detection).
- **Expansion header J203 (2x6):** IO1, IO11, IO40, IO41, IO47 and IO48 are free (the last five were the CC1101) and unused by the config.

## I2S contract with the XMOS firmware

The ESP is the I2S **secondary** on both buses, the XMOS generates all clocks. This is the same as on the Voice PE, and the firmware in [`../xmos/`](../xmos/) implements it.

| | Bus 1 – playback | Bus 2 – microphones |
|---|---|---|
| ESP pins | BCLK IO6, LRCK IO7, data IO10 (`I2S_DIN_SEC`, ESP output) | BCLK IO13, LRCK IO14, data IO15 (`I2S2_DATA`, ESP input) |
| Direction | ESP → XMOS → PCM5102A (`I2S_DAC_DIN`) | XMOS → ESP |
| Sample rate | 48 kHz | 16 kHz |
| Format | Philips I2S, 32-bit slots, stereo | Philips I2S, 32-bit slots, stereo |
| Content | Left/right audio, passed through to the DAC | Left (slot 0): processed audio for speech recognition. Right (slot 1): audio for wake word detection. Both may carry the same signal. |

Other expectations:

- The XMOS releases `RST_DAC` (PCM5102A `XSMT`) once the DAC clocks are stable.
- The clocks should keep running continuously. The ESP speaker uses `timeout: never`.
- The XMOS sits on the shared I2C bus (IO8/IO9). It must not use 0x76 (BME280).

If the XMOS firmware ends up with different rates or channel use, change `sample_rate`, `channel` and the `channels:` index in `micro_wake_word` and `voice_assistant` to match.

## Open points to check on real hardware

- **ESP module variant:** the config assumes ESP32-S3-WROOM-1 **N16R8** (16 MB flash, 8 MB octal PSRAM). The PSRAM is required for wake word plus media player.
- **I2C addresses:** run an I2C scan on the first board (`scan: true` is on, the result is in the boot log). Expected: 0x10, 0x18, 0x42, 0x59, 0x62, 0x76.
- **Light sensor:** check that the LED ring doesn't shine into the VEML3235SL (compare Illuminance with the ring off and at full brightness), and set the `multiply` filter for the case window against a lux meter or phone app.
- **IR receive with DMA:** learn a short code (TV remote) and a long one (air conditioner). If long codes are cut off or the receiver doesn't work at all, remove `use_dma` and set `rmt_symbols: 192` (all receive memory, codes up to about 190 timings).
- **Knock tuning:** the knock thresholds are educated guesses. Tune them with the case closed, see [Knock detection](#knock-detection).
- **Wake word gain:** `wake_word_gain` is 4, like the Voice PE. Tune it once the XMOS output level is known.
- **BME280 offset:** calibrate the temperature offset in the closed case.
