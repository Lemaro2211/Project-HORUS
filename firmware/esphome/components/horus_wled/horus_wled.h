// PROJECT HORUS - WLED UDP realtime receiver for ESP-IDF.
#pragma once

#include "esphome/core/defines.h"

#ifdef USE_NETWORK

#include "esphome/components/light/addressable_light_effect.h"
#include "esphome/components/socket/socket.h"
#include "esphome/core/component.h"

#include <cstddef>
#include <cstdint>
#include <memory>

namespace esphome::horus_wled {

class WledUdpLightEffect;

/// Owns the UDP socket and hands packets to the effect that is running.
class WledUdpReceiver : public Component {
 public:
  void setup() override;
  void loop() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  void set_port(uint16_t port) { this->port_ = port; }
  void set_active_effect(WledUdpLightEffect *effect) { this->active_effect_ = effect; }
  void clear_active_effect(WledUdpLightEffect *effect) {
    if (this->active_effect_ == effect)
      this->active_effect_ = nullptr;
  }

 protected:
  uint16_t port_{21324};
  std::unique_ptr<socket::UDPSocket> socket_;
  WledUdpLightEffect *active_effect_{nullptr};
};

/// Light effect that shows the pixels received over WLED UDP realtime.
class WledUdpLightEffect : public light::AddressableLightEffect {
 public:
  explicit WledUdpLightEffect(const char *name) : AddressableLightEffect(name) {}

  void start() override;
  void stop() override;
  void apply(light::AddressableLight &it, const Color &current_color) override;

  void set_receiver(WledUdpReceiver *receiver) { this->receiver_ = receiver; }
  void set_blank_on_start(bool blank_on_start) { this->blank_on_start_ = blank_on_start; }

  /// Called by the receiver for every packet while this effect runs.
  void process_packet(const uint8_t *data, size_t length);

 protected:
  void blank_();

  WledUdpReceiver *receiver_{nullptr};
  bool blank_on_start_{true};
  uint32_t last_packet_ms_{0};
  uint32_t timeout_ms_{0};
  bool showing_stream_{false};
};

}  // namespace esphome::horus_wled

#endif  // USE_NETWORK
