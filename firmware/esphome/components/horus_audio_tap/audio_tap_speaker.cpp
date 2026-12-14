// PROJECT HORUS - pass-through speaker that measures the music for the LED ring.
#include "audio_tap_speaker.h"

#ifdef USE_ESP32

#include "esphome/core/hal.h"
#include "esphome/core/log.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace esphome::horus_audio_tap {

static const char *const TAG = "horus_audio_tap";

// Give up waiting for the output speaker to start after this long
static constexpr uint32_t START_TIMEOUT_MS = 5000;
// Values older than this are reported as silence
static constexpr uint32_t STALE_MS = 300;
// Band centre frequencies in Hz, roughly one band per octave
static constexpr float BAND_CENTERS_HZ[NUM_BANDS] = {63.0f, 160.0f, 400.0f, 1000.0f,
                                                     2500.0f, 5000.0f, 9000.0f, 14000.0f};
static constexpr float BAND_Q = 1.2f;
// Music has much more energy in the bass. Lift the higher bands so all bars
// move: +3 dB per band.
static constexpr float BAND_TILT_DB = 3.0f;
// Map -54 dBFS .. -6 dBFS to 0 .. 1
static constexpr float FLOOR_DB = -54.0f;
static constexpr float RANGE_DB = 48.0f;

static float to_level(float mean_square) {
  const float db = 10.0f * log10f(mean_square + 1e-10f);
  return std::min(1.0f, std::max(0.0f, (db - FLOOR_DB) / RANGE_DB));
}

AudioTapSpeaker::AudioTapSpeaker() {
  for (auto &band : this->bands_)
    band.store(0.0f);
}

void AudioTapSpeaker::setup() {
  // Pass the output's playback progress on to whoever feeds this speaker
  // (the resampler uses it for the media position).
  this->output_speaker_->add_audio_output_callback(
      [this](uint32_t new_frames, int64_t write_timestamp) { this->audio_output_callback_(new_frames, write_timestamp); });
}

void AudioTapSpeaker::dump_config() {
  ESP_LOGCONFIG(TAG,
                "Audio tap speaker:\n"
                "  Bands: %u",
                (unsigned) NUM_BANDS);
}

void AudioTapSpeaker::start() {
  if (this->state_ == speaker::STATE_RUNNING || this->state_ == speaker::STATE_STARTING)
    return;
  this->output_speaker_->set_audio_stream_info(this->audio_stream_info_);
  this->output_speaker_->start();
  this->state_ = speaker::STATE_STARTING;
  this->state_start_ms_ = millis();
}

void AudioTapSpeaker::stop() {
  this->output_speaker_->stop();
  if (this->state_ != speaker::STATE_STOPPED) {
    this->state_ = speaker::STATE_STOPPING;
    this->state_start_ms_ = millis();
  }
}

void AudioTapSpeaker::finish() {
  this->output_speaker_->finish();
  if (this->state_ != speaker::STATE_STOPPED) {
    this->state_ = speaker::STATE_STOPPING;
    this->state_start_ms_ = millis();
  }
}

void AudioTapSpeaker::set_volume(float volume) {
  this->volume_ = volume;
  this->output_speaker_->set_volume(volume);
}

void AudioTapSpeaker::set_mute_state(bool mute_state) {
  this->mute_state_ = mute_state;
  this->output_speaker_->set_mute_state(mute_state);
}

void AudioTapSpeaker::loop() {
  // Mirror the output speaker's state, so the component feeding this speaker
  // sees the same start/stop behaviour as without the tap.
  switch (this->state_) {
    case speaker::STATE_STARTING:
      if (this->output_speaker_->is_running()) {
        this->state_ = speaker::STATE_RUNNING;
      } else if (millis() - this->state_start_ms_ > START_TIMEOUT_MS) {
        ESP_LOGW(TAG, "Output speaker did not start");
        this->stop();
      }
      break;
    case speaker::STATE_RUNNING:
      if (this->output_speaker_->is_stopped())
        this->state_ = speaker::STATE_STOPPED;
      break;
    case speaker::STATE_STOPPING:
      if (this->output_speaker_->is_stopped())
        this->state_ = speaker::STATE_STOPPED;
      break;
    case speaker::STATE_STOPPED:
      break;
  }
}

size_t AudioTapSpeaker::play(const uint8_t *data, size_t length, TickType_t ticks_to_wait) {
  if (!this->output_speaker_->is_running()) {
    if (ticks_to_wait > 0)
      vTaskDelay(ticks_to_wait);
    return 0;
  }
  // The resampler may update the stream format from its own task
  if (this->output_speaker_->get_audio_stream_info() != this->audio_stream_info_)
    this->output_speaker_->set_audio_stream_info(this->audio_stream_info_);

  const size_t written = this->output_speaker_->play(data, length, ticks_to_wait);
  if (written > 0)
    this->analyze_(data, written);
  return written;
}

void AudioTapSpeaker::configure_filters_(uint32_t sample_rate) {
  this->filter_sample_rate_ = sample_rate;
  this->window_frames_ = std::max<uint32_t>(64, sample_rate / 50);  // 20 ms per measurement
  const float fs = static_cast<float>(sample_rate);
  for (size_t b = 0; b < NUM_BANDS; b++) {
    Biquad &f = this->filters_[b];
    f = Biquad{};
    this->band_gain_[b] = powf(10.0f, (BAND_TILT_DB * b) / 10.0f);
    const float fc = BAND_CENTERS_HZ[b];
    if (fc >= 0.45f * fs)
      continue;  // band above what this sample rate can carry
    // RBJ band pass, constant 0 dB peak gain
    const float w0 = 2.0f * static_cast<float>(M_PI) * fc / fs;
    const float alpha = sinf(w0) / (2.0f * BAND_Q);
    const float a0 = 1.0f + alpha;
    f.b0 = alpha / a0;
    f.b2 = -alpha / a0;
    f.a1 = -2.0f * cosf(w0) / a0;
    f.a2 = (1.0f - alpha) / a0;
    f.enabled = true;
  }
  this->sum_sq_ = 0;
  std::fill(std::begin(this->band_sum_sq_), std::end(this->band_sum_sq_), 0.0f);
  this->frames_in_window_ = 0;
}

void AudioTapSpeaker::analyze_(const uint8_t *data, size_t length) {
  const audio::AudioStreamInfo &info = this->audio_stream_info_;
  const uint8_t channels = info.get_channels();
  if (info.get_bits_per_sample() != 16 || channels < 1 || channels > 2)
    return;
  if (info.get_sample_rate() != this->filter_sample_rate_)
    this->configure_filters_(info.get_sample_rate());

  const size_t frame_bytes = 2 * channels;
  const size_t frames = length / frame_bytes;
  for (size_t i = 0; i < frames; i++) {
    int16_t samples[2] = {0, 0};
    std::memcpy(samples, data + i * frame_bytes, frame_bytes);  // no alignment assumptions
    const float x = (channels == 2 ? 0.5f * (samples[0] + samples[1]) : samples[0]) * (1.0f / 32768.0f);

    this->sum_sq_ += x * x;
    for (size_t b = 0; b < NUM_BANDS; b++) {
      Biquad &f = this->filters_[b];
      if (!f.enabled)
        continue;
      // Transposed direct form II, b1 = 0
      const float y = f.b0 * x + f.z1;
      f.z1 = -f.a1 * y + f.z2;
      f.z2 = f.b2 * x - f.a2 * y;
      this->band_sum_sq_[b] += y * y;
    }

    if (++this->frames_in_window_ >= this->window_frames_) {
      const float n = static_cast<float>(this->frames_in_window_);
      this->level_.store(to_level(this->sum_sq_ / n));
      for (size_t b = 0; b < NUM_BANDS; b++)
        this->bands_[b].store(to_level(this->band_gain_[b] * this->band_sum_sq_[b] / n));
      this->last_update_ms_.store(millis());
      this->sum_sq_ = 0;
      std::fill(std::begin(this->band_sum_sq_), std::end(this->band_sum_sq_), 0.0f);
      this->frames_in_window_ = 0;
    }
  }
}

bool AudioTapSpeaker::is_fresh_() const { return (millis() - this->last_update_ms_.load()) < STALE_MS; }

float AudioTapSpeaker::get_level() const { return this->is_fresh_() ? this->level_.load() : 0.0f; }

float AudioTapSpeaker::get_band(size_t band) const {
  if (band >= NUM_BANDS || !this->is_fresh_())
    return 0.0f;
  return this->bands_[band].load();
}

}  // namespace esphome::horus_audio_tap

#endif  // USE_ESP32
