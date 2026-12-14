"""Speaker platform: forwards audio to another speaker and measures it.

Example:

    speaker:
      - platform: horus_audio_tap
        id: music_tap
        output_speaker: media_mixer_input
        sample_rate: 48000
        num_channels: 2
        bits_per_sample: 16

Lambdas can read id(music_tap).get_level() and id(music_tap).get_band(0..7),
all in the range 0.0 to 1.0.
"""

import esphome.codegen as cg
from esphome.components import audio, speaker
import esphome.config_validation as cv
from esphome.const import (
    CONF_BITS_PER_SAMPLE,
    CONF_ID,
    CONF_NUM_CHANNELS,
    CONF_OUTPUT_SPEAKER,
    CONF_SAMPLE_RATE,
    PLATFORM_ESP32,
)
from esphome.types import ConfigType

from . import horus_audio_tap_ns

AUTO_LOAD = ["audio"]
DEPENDENCIES = ["speaker"]

AudioTapSpeaker = horus_audio_tap_ns.class_(
    "AudioTapSpeaker", cg.Component, speaker.Speaker
)


def _set_stream_limits(config: ConfigType) -> ConfigType:
    # The tap passes audio through unchanged, so it accepts exactly the
    # stream format that is configured for it.
    audio.set_stream_limits(
        min_bits_per_sample=config[CONF_BITS_PER_SAMPLE],
        max_bits_per_sample=config[CONF_BITS_PER_SAMPLE],
        min_channels=config[CONF_NUM_CHANNELS],
        max_channels=config[CONF_NUM_CHANNELS],
        min_sample_rate=config[CONF_SAMPLE_RATE],
        max_sample_rate=config[CONF_SAMPLE_RATE],
    )(config)
    return config


CONFIG_SCHEMA = cv.All(
    speaker.SPEAKER_SCHEMA.extend(
        {
            cv.GenerateID(): cv.declare_id(AudioTapSpeaker),
            cv.Required(CONF_OUTPUT_SPEAKER): cv.use_id(speaker.Speaker),
            # Only 16 bit PCM is analysed. The format must match what the
            # component feeding this speaker sends.
            cv.Optional(CONF_BITS_PER_SAMPLE, default=16): cv.one_of(16, int=True),
            cv.Optional(CONF_NUM_CHANNELS, default=2): cv.int_range(min=1, max=2),
            cv.Optional(CONF_SAMPLE_RATE, default=48000): cv.int_range(
                min=8000, max=96000
            ),
        }
    ).extend(cv.COMPONENT_SCHEMA),
    cv.only_on([PLATFORM_ESP32]),
    _set_stream_limits,
)


async def to_code(config: ConfigType) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await speaker.register_speaker(var, config)
    output = await cg.get_variable(config[CONF_OUTPUT_SPEAKER])
    cg.add(var.set_output_speaker(output))
