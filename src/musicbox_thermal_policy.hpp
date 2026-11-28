#ifndef MUSICBOX_THERMAL_POLICY_HPP
#define MUSICBOX_THERMAL_POLICY_HPP

#include <cmath>
#include <stdint.h>

namespace musicbox {
// Additional enclosure/surface supervision, NOT a lithium battery charger controller.
enum class ThermalFault : uint8_t { none, sensor, hot, cold, stale };
class ThermalPolicy {
public:
  static constexpr float stopC = 40.0f;
  static constexpr uint32_t staleMs = 3500;
  void begin(uint32_t now) { started = last = now; }
  void sample(uint32_t now, float a, float b, bool valid) {
    tick(now); // A late sample must not conceal an earlier loss of supervision.
    if (failed()) return;
    if (!valid || !std::isfinite(a) || !std::isfinite(b) ||
        a < -55 || b < -55 || a > 125 || b > 125) {
      fault = ThermalFault::sensor;
    } else if (a >= stopC || b >= stopC) {
      fault = ThermalFault::hot;
    } else if (a <= 0 || b <= 0) {
      fault = ThermalFault::cold;
    } else {
      last = now;
      if (samples < 3) ++samples;
    }
  }
  void tick(uint32_t now) {
    if (!failed() && uint32_t(now - (samples ? last : started)) >= staleMs)
      fault = ThermalFault::stale;
  }
  bool ready() const { return samples == 3 && !failed(); }
  bool failed() const { return fault != ThermalFault::none; }
  ThermalFault reason() const { return fault; }
private:
  ThermalFault fault{ThermalFault::none};
  uint8_t samples{0};
  uint32_t started{0}, last{0};
};
} // namespace musicbox
#endif
