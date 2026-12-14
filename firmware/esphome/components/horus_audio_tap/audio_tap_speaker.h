// PROJECT HORUS - pass-through speaker that measures the music for the LED ring.
//
// Sits between a resampler and a mixer input:
//   media_resampler -> AudioTapSpeaker -> media_mixer_input -> mixer -> I2S
// Audio is forwarded unchanged. On the way through, the tap computes the
// overall level and the energy in NUM_BANDS frequency bands, which LED effects
// read with get_level() and get_band().
#pragma once

#include "esphome/core/defines.h"

#ifdef USE_ESP32

#include "esphome/components/speaker/speaker.h"
#include "esphome/core/component.h"

#include <atomic>
#include <cstddef>
#include <cstdint>

namespace esphome::horus_audio_tap {

static constexpr size_t NUM_BANDS = 8;

class AudioTapSpeaker : public Component, public speaker::Speaker {
 public:
  AudioTapSpeaker();

  void setup() override;
  void loop() override;
  void dump_config() override;

  // speaker::Speaker
  size_t play(const uint8_t *data, size_t length, TickType_t ticks_to_wait) override;
  size_t play(const uint8_t *data, size_t length) override { return this->play(data, length, 0); }
  void start() override;
  void stop() override;
  void finish() override;
  void set_pause_state(bool pause_state) override { this->output_speaker_->set_pause_state(pause_state); }
  bool get_pause_state() const override { return this->output_speaker_->get_pause_state(); }
  bool has_buffered_data() const override { return this->output_speaker_->has_buffered_data(); }
  void set_volume(float volume) override;
  float get_volume() override { return this->output_speaker_->get_volume(); }
  void set_mute_state(bool mute_state) override;
  bool get_mute_state() override { return this->output_speaker_->get_mute_state(); }

  void set_output_speaker(speaker::Speaker *output_speaker) { this->output_speaker_ = output_speaker; }

  /// Overall level of the music, 0.0 (silence, -54 dBFS) to 1.0 (-6 dBFS and louder).
  /// Returns 0 when no audio has passed for a moment.
  float get_level() const;
  /// Level of one frequency band (0 = bass ... NUM_BANDS - 1 = treble), same scale as get_level().
  float get_band(size_t band) const;
  size_t get_band_count() const { return NUM_BANDS; }

 protected:
  void configure_filters_(uint32_t sample_rate);
  void analyze_(const uint8_t *data, size_t length);
  bool is_fresh_() const;

  speaker::Speaker *output_speaker_{nullptr};
  uint32_t state_start_ms_{0};

  // Analysis state, only touched by the thread that calls play()
  struct Biquad {
    float b0{0}, b2{0}, a1{0}, a2{0};  // band pass: b1 = 0
    float z1{0}, z2{0};
    bool enabled{false};
  };
  Biquad filters_[NUM_BANDS];
  float band_gain_[NUM_BANDS]{};
  uint32_t filter_sample_rate_{0};
  float sum_sq_{0};
  float band_sum_sq_[NUM_BANDS]{};
  uint32_t frames_in_window_{0};
  uint32_t window_frames_{1024};

  // Results, written by the audio thread and read by the main loop
  std::atomic<float> level_{0.0f};
  std::atomic<float> bands_[NUM_BANDS];
  std::atomic<uint32_t> last_update_ms_{0};
};

}  // namespace esphome::horus_audio_tap

#endif  // USE_ESP32
