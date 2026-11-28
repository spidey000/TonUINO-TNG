#include "musicbox_thermal_policy.hpp"
#include <assert.h>
#include <limits>
#include <iostream>
using namespace musicbox;

static ThermalPolicy healthy(uint32_t start = 0) {
  ThermalPolicy p;
  p.begin(start);
  p.sample(start + 750, 25, 26, true);
  assert(!p.ready());
  p.sample(start + 1750, 25, 26, true);
  assert(!p.ready());
  p.sample(start + 2750, 25, 26, true);
  assert(p.ready());
  return p;
}
int main() {
  auto hot = healthy();
  hot.sample(3750, 40, 25, true);
  assert(hot.reason() == ThermalFault::hot && !hot.ready());
  hot.sample(4750, 20, 20, true);
  assert(hot.reason() == ThermalFault::hot); // No automatic restart after cooling.
  auto secondHot = healthy();
  secondHot.sample(3750, 20, 40, true);
  assert(secondHot.reason() == ThermalFault::hot);
  auto cold = healthy();
  cold.sample(3750, 0, 25, true);
  assert(cold.reason() == ThermalFault::cold);
  auto invalid = healthy();
  invalid.sample(3750, 25, 25, false);
  assert(invalid.reason() == ThermalFault::sensor);
  auto nan = healthy();
  nan.sample(3750, std::numeric_limits<float>::quiet_NaN(), 25, true);
  assert(nan.reason() == ThermalFault::sensor);
  auto infinity = healthy();
  infinity.sample(3750, 25, std::numeric_limits<float>::infinity(), true);
  assert(infinity.reason() == ThermalFault::sensor);
  auto startup85 = ThermalPolicy{};
  startup85.begin(0);
  startup85.sample(750, 85, 85, true);
  assert(startup85.failed()); // DS18B20 power-on scratchpad must not enable playback.
  auto missing = ThermalPolicy{};
  missing.begin(100);
  missing.tick(3599);
  assert(!missing.failed());
  missing.tick(3600);
  assert(missing.reason() == ThermalFault::stale);
  auto stale = healthy();
  stale.sample(6250, 25, 25, true);
  assert(stale.reason() == ThermalFault::stale); // A late reading cannot clear a gap.
  auto rollover = healthy(0xfffff800U);
  rollover.tick(uint32_t(0xfffff800U + 6250U));
  assert(rollover.reason() == ThermalFault::stale);
  auto boundary = healthy();
  boundary.sample(3750, 0.1f, 39.9f, true);
  assert(boundary.ready());
  std::cout << "Thermal warmup, both probes, limits, invalid/stale data and rollover passed\n";
}
