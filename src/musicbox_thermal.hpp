#ifndef MUSICBOX_THERMAL_HPP
#define MUSICBOX_THERMAL_HPP

#include "constants.hpp"
#ifdef MUSICBOX_THERMAL
#ifndef MUSICBOX_BEBE
#error "Thermal supervision requires the MusicBox profile."
#endif
#ifdef SPKONOFF
#error "GPIO15 is reserved for MusicBox temperature sensors, not amp enable."
#endif
#include <OneWire.h>
#include <atomic>
#include "musicbox_thermal_policy.hpp"

class MusicBoxThermal {
public:
  static constexpr uint8_t dataPin = 15;
  void begin();
  void loop();
  bool ready() const { return policy.ready(); }
  bool failed() const { return policy.failed(); }
  musicbox::ThermalFault fault() const { return policy.reason(); }
  int16_t temperatureHundredths(uint8_t i) const { return temperatures[i].load(); }
  uint8_t status() const { return publishedStatus.load(); }
private:
  void requestConversion(uint32_t now);
  bool readTemperature(uint8_t i, float& value);
  void publish();
  OneWire wire{dataPin};
  uint8_t addresses[2][8]{};
  musicbox::ThermalPolicy policy;
  std::atomic<int16_t> temperatures[2]{{-32768}, {-32768}};
  std::atomic<uint8_t> publishedStatus{0}; // 0 checking, 1 ready, 2+ fault enum.
  uint32_t requestedAt{0}, nextAt{0};
  bool pending{false};
};
#endif
#endif
