# HORUS Home Assistant package

Notification colour and display time per type, set in Home Assistant. The HORUS firmware takes both with every notification, so new types need no new firmware.

| File | Contents |
|---|---|
| [`horus_notifications.yaml`](horus_notifications.yaml) | Package: colour slider and display time per type, and the scripts `horus_notify`, `horus_clear_notification` and `horus_notify_default_colours` |

## Install

1. Copy `horus_notifications.yaml` to `<config>/packages/` in Home Assistant.
2. If you don't use packages yet, add this to `configuration.yaml`:
   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```
3. Restart Home Assistant.
4. Run the script **HORUS set default notification colours and times** once. It sets the colours and times below. After that they keep their values.

The package calls the device actions `esphome.horus_notify_led` and `esphome.horus_clear_notification`. They exist when the ESPHome device is called `horus` (the default in `horus.yaml`). If yours has another name, replace `esphome.horus_` in the file.

## Colours and times

Each type has two settings:

- **HORUS colour ...**: slider, hue 0–255 around the colour wheel.
- **HORUS time ...**: how long the notification stays on the ring, in seconds. `0` = until the knob is pressed (at most 30 minutes).

| Type | Settings | Default colour | Default time |
|---|---|---|---|
| `doorbell` | HORUS colour / time doorbell | 43, yellow | 60 s |
| `washer` | HORUS colour / time washing machine | 128, cyan | 0, until pressed |
| `door` | HORUS colour / time door open | 21, orange | 0, until pressed |
| `alarm` | HORUS colour / time alarm | 0, red | 0, until pressed |
| `other` | HORUS colour / time other | 170, blue | 300 s |

A type without its own settings uses those of `other`.

Hue values: 0 red, 21 orange, 43 yellow, 85 green, 128 cyan, 170 blue, 213 magenta.

The notification ends at once when its time is up. A press on the knob or `script.horus_clear_notification` ends it earlier.

## Use

```yaml
action: script.horus_notify
data:
  type: doorbell        # required
  pattern: blink        # optional: pulse (default), blink, solid
  duration: 60          # optional: overrides "HORUS time ..." for this call
  saturation: 255       # optional: 0 = white, 255 = full colour (default)
```

A **press on the HORUS knob** clears the notification shown, and that press does nothing else. `script.horus_clear_notification` clears it from Home Assistant. A new notification replaces the one shown.

## Example automations

Doorbell, blinks (for the time set in **HORUS time doorbell**, 60 s by default):

```yaml
automation:
  - alias: HORUS doorbell
    triggers:
      - trigger: state
        entity_id: binary_sensor.doorbell   # your doorbell
        to: "on"
    actions:
      - action: script.horus_notify
        data:
          type: doorbell
          pattern: blink
```

Washing machine finished, pulses until the knob is pressed (**HORUS time washing machine** = 0). Uses a power plug: below 5 W for 3 minutes after it was running:

```yaml
automation:
  - alias: HORUS washing machine finished
    triggers:
      - trigger: numeric_state
        entity_id: sensor.washing_machine_power   # your power plug
        below: 5
        for: "00:03:00"
    conditions:
      - condition: template
        value_template: "{{ trigger.from_state.state | float(0) >= 5 }}"
    actions:
      - action: script.horus_notify
        data:
          type: washer
```

Door open for more than 5 minutes, cleared again when it closes:

```yaml
automation:
  - alias: HORUS door left open
    triggers:
      - trigger: state
        entity_id: binary_sensor.balcony_door   # your door sensor
        to: "on"
        for: "00:05:00"
        id: open
      - trigger: state
        entity_id: binary_sensor.balcony_door
        to: "off"
        id: closed
    actions:
      - choose:
          - conditions:
              - condition: trigger
                id: open
            sequence:
              - action: script.horus_notify
                data:
                  type: door
          - conditions:
              - condition: trigger
                id: closed
            sequence:
              - action: script.horus_clear_notification
```

React to the knob press, for example to log who saw the notification. Needs *Allow the device to perform Home Assistant actions* in the ESPHome device options:

```yaml
automation:
  - alias: HORUS notification acknowledged
    triggers:
      - trigger: event
        event_type: esphome.horus_notification_acknowledged
    actions:
      - action: logbook.log
        data:
          name: HORUS
          message: Notification acknowledged on the knob
```

## Add your own type

For example `mail`:

1. In `horus_notifications.yaml`, copy one `horus_notify_hue_...` and one `horus_notify_time_...` entry and name them `horus_notify_hue_mail` and `horus_notify_time_mail` (the part after `horus_notify_hue_` or `horus_notify_time_` is the type).
2. Optional: add `mail` to the `options` of the `type` field, so it shows in the dropdown. Typing it works anyway.
3. Reload: *Developer tools → YAML → Input numbers* and *Scripts* (or restart).
4. Set its colour and time and use `type: mail`.

Without its own settings, a type uses those of `other`. A type can also have only one of the two; the other then comes from `other`.
