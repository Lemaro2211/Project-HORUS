"""PROJECT HORUS: WLED UDP realtime receiver for ESP-IDF.

ESPHome's own `wled` light effect only works with the Arduino framework, and
HORUS has to use ESP-IDF (micro_wake_word needs it). This component receives
the WLED UDP realtime protocol (WARLS, DRGB, DRGBW, DNRGB) with ESPHome's
socket API instead, so it works on ESP-IDF.

    horus_wled:
      port: 21324

    light:
      - platform: esp32_rmt_led_strip
        effects:
          - wled_udp:
              name: "WLED"
"""

import esphome.codegen as cg
from esphome.components import socket
from esphome.components.light.effects import register_addressable_effect
from esphome.components.light.types import AddressableLightEffect
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_NAME, CONF_PORT
from esphome.core import ID
from esphome.cpp_generator import MockObj
from esphome.types import ConfigType

CODEOWNERS = ["@Lemaro2211"]
AUTO_LOAD = ["socket"]
DEPENDENCIES = ["network"]

CONF_HORUS_WLED_ID = "horus_wled_id"
CONF_BLANK_ON_START = "blank_on_start"

horus_wled_ns = cg.esphome_ns.namespace("horus_wled")
WledUdpReceiver = horus_wled_ns.class_("WledUdpReceiver", cg.Component)
WledUdpLightEffect = horus_wled_ns.class_("WledUdpLightEffect", AddressableLightEffect)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(WledUdpReceiver),
            cv.Optional(CONF_PORT, default=21324): cv.port,
        }
    ).extend(cv.COMPONENT_SCHEMA),
    socket.consume_sockets(1, "horus_wled", socket.SocketType.UDP),
)


async def to_code(config: ConfigType) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_port(config[CONF_PORT]))


@register_addressable_effect(
    "wled_udp",
    WledUdpLightEffect,
    "WLED",
    {
        cv.GenerateID(CONF_HORUS_WLED_ID): cv.use_id(WledUdpReceiver),
        cv.Optional(CONF_BLANK_ON_START, default=True): cv.boolean,
    },
)
async def wled_udp_effect_to_code(config: ConfigType, effect_id: ID) -> MockObj:
    receiver = await cg.get_variable(config[CONF_HORUS_WLED_ID])
    effect = cg.new_Pvariable(effect_id, config[CONF_NAME])
    cg.add(effect.set_receiver(receiver))
    cg.add(effect.set_blank_on_start(config[CONF_BLANK_ON_START]))
    return effect
