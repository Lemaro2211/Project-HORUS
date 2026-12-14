// PROJECT HORUS - WLED UDP realtime receiver for ESP-IDF.
//
// WLED UDP realtime protocol (default port 21324). Byte 0 is the protocol,
// byte 1 the timeout in seconds (255 = no timeout), then the pixel data:
//   1 WARLS : [index, R, G, B] ... (up to 255 LEDs)
//   2 DRGB  : [R, G, B] ... from LED 0
//   3 DRGBW : [R, G, B, W] ... from LED 0
//   4 DNRGB : [start high, start low], then [R, G, B] ... from the start index
// Protocol 0 (WLED notifier / sync) is not supported and is ignored.
#include "horus_wled.h"

#ifdef USE_NETWORK

#include "esphome/core/hal.h"
#include "esphome/core/log.h"

namespace esphome::horus_wled {

static const char *const TAG = "horus_wled";

static constexpr uint8_t PROTO_WARLS = 1;
static constexpr uint8_t PROTO_DRGB = 2;
static constexpr uint8_t PROTO_DRGBW = 3;
static constexpr uint8_t PROTO_DNRGB = 4;
static constexpr uint8_t TIMEOUT_NEVER = 255;
// Used when a sender asks for a timeout of 0 s
static constexpr uint32_t DEFAULT_TIMEOUT_MS = 2000;

void WledUdpReceiver::setup() {
  this->socket_ = socket::socket_ip_udp(IPPROTO_IP);
  if (!this->socket_) {
    ESP_LOGW(TAG, "Could not create socket: errno %d", errno);
    this->mark_failed();
    return;
  }
  int enable = 1;
  if (this->socket_->setsockopt(SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(int)) != 0) {
    ESP_LOGW(TAG, "Socket unable to set reuseaddr: errno %d", errno);
  }
  if (this->socket_->setblocking(false) != 0) {
    ESP_LOGW(TAG, "Socket unable to set nonblocking mode: errno %d", errno);
    this->mark_failed();
    return;
  }
  struct sockaddr_storage server;
  socklen_t sl = socket::set_sockaddr_any((struct sockaddr *) &server, sizeof(server), this->port_);
  if (sl == 0) {
    ESP_LOGW(TAG, "Socket unable to set sockaddr: errno %d", errno);
    this->mark_failed();
    return;
  }
  if (this->socket_->bind((struct sockaddr *) &server, sizeof(server)) != 0) {
    ESP_LOGW(TAG, "Socket unable to bind to port %u: errno %d", this->port_, errno);
    this->mark_failed();
    return;
  }
}

void WledUdpReceiver::dump_config() {
  ESP_LOGCONFIG(TAG,
                "WLED UDP realtime receiver:\n"
                "  Port: %u",
                this->port_);
}

void WledUdpReceiver::loop() {
  uint8_t buf[1460];
  ssize_t len;
  // Always drain the socket, also while no WLED effect runs
  while ((len = this->socket_->read(buf, sizeof(buf))) > 0) {
    if (this->active_effect_ != nullptr)
      this->active_effect_->process_packet(buf, static_cast<size_t>(len));
  }
}

void WledUdpLightEffect::start() {
  AddressableLightEffect::start();
  this->last_packet_ms_ = 0;
  this->showing_stream_ = false;
  if (this->blank_on_start_)
    this->blank_();
  if (this->receiver_ != nullptr)
    this->receiver_->set_active_effect(this);
}

void WledUdpLightEffect::stop() {
  if (this->receiver_ != nullptr)
    this->receiver_->clear_active_effect(this);
  AddressableLightEffect::stop();
}

void WledUdpLightEffect::blank_() {
  auto *it = this->get_addressable_();
  it->all() = Color::BLACK;
  it->schedule_show();
}

void WledUdpLightEffect::apply(light::AddressableLight &it, const Color &current_color) {
  // Pixels are written when packets arrive. Here we only handle the timeout:
  // when the sender stops, go dark instead of freezing the last frame.
  if (this->showing_stream_ && this->timeout_ms_ != 0 && millis() - this->last_packet_ms_ > this->timeout_ms_) {
    this->showing_stream_ = false;
    this->blank_();
  }
}

void WledUdpLightEffect::process_packet(const uint8_t *data, size_t length) {
  if (length < 2)
    return;
  auto *it = this->get_addressable_();
  const int32_t count = it->size();
  const uint8_t protocol = data[0];
  const uint8_t timeout_s = data[1];

  switch (protocol) {
    case PROTO_WARLS:
      for (size_t i = 2; i + 4 <= length; i += 4) {
        const int32_t led = data[i];
        if (led < count)
          (*it)[led].set(Color(data[i + 1], data[i + 2], data[i + 3]));
      }
      break;
    case PROTO_DRGB: {
      int32_t led = 0;
      for (size_t i = 2; i + 3 <= length && led < count; i += 3, led++)
        (*it)[led].set(Color(data[i], data[i + 1], data[i + 2]));
      break;
    }
    case PROTO_DRGBW: {
      int32_t led = 0;
      for (size_t i = 2; i + 4 <= length && led < count; i += 4, led++)
        (*it)[led].set(Color(data[i], data[i + 1], data[i + 2], data[i + 3]));
      break;
    }
    case PROTO_DNRGB: {
      if (length < 4)
        return;
      int32_t led = (static_cast<int32_t>(data[2]) << 8) | data[3];
      for (size_t i = 4; i + 3 <= length && led < count; i += 3, led++)
        (*it)[led].set(Color(data[i], data[i + 1], data[i + 2]));
      break;
    }
    default:
      ESP_LOGV(TAG, "Ignoring packet with protocol %u", protocol);
      return;
  }

  if (timeout_s == TIMEOUT_NEVER) {
    this->timeout_ms_ = 0;
  } else {
    this->timeout_ms_ = timeout_s == 0 ? DEFAULT_TIMEOUT_MS : timeout_s * 1000u;
  }
  this->last_packet_ms_ = millis();
  this->showing_stream_ = true;
  it->schedule_show();
}

}  // namespace esphome::horus_wled

#endif  // USE_NETWORK
