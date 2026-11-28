#include "musicbox_thermal.hpp"
#ifdef MUSICBOX_THERMAL
#include <Arduino.h>
#include <cstring>

void MusicBoxThermal::publish() {
  publishedStatus.store(policy.failed() ? 1 + static_cast<uint8_t>(policy.reason()) :
                        policy.ready() ? 1 : 0);
}

void MusicBoxThermal::begin() {
  const uint32_t now = millis();
  policy.begin(now);
  wire.begin(dataPin);
  wire.reset_search();
  uint8_t address[8];
  uint8_t count = 0;
  bool valid = true;
  while (wire.search(address)) {
    if (count >= 2 || address[0] != 0x28 || OneWire::crc8(address, 7) != address[7]) {
      valid = false;
      break;
    }
    std::memcpy(addresses[count++], address, 8);
  }
  // Both probes share the same conservative limits; role/order cannot weaken a cutoff.
  if (!valid || count != 2 || std::memcmp(addresses[0], addresses[1], 8) == 0) {
    policy.sample(now, 0, 0, false);
    publish();
    return;
  }
  requestConversion(now);
  publish();
}

void MusicBoxThermal::requestConversion(uint32_t now) {
  if (!wire.reset()) {
    policy.sample(now, 0, 0, false);
    publish();
    return;
  }
  wire.skip();
  wire.write(0x44, 0); // Externally powered DS18B20s, never parasite powered.
  requestedAt = now;
  pending = true;
}

bool MusicBoxThermal::readTemperature(uint8_t i, float& value) {
  if (!wire.reset()) return false;
  wire.select(addresses[i]);
  wire.write(0xBE);
  uint8_t data[9];
  for (auto& byte : data) byte = wire.read();
  // An all-zero scratchpad has a valid CRC but is not a valid DS18B20 reply.
  bool nonzero = false;
  for (uint8_t j = 0; j < 8; ++j) nonzero |= data[j] != 0;
  if (!nonzero || OneWire::crc8(data, 8) != data[8]) return false;
  const int16_t raw = static_cast<int16_t>((uint16_t(data[1]) << 8) | data[0]);
  value = raw / 16.0f;
  return true;
}

void MusicBoxThermal::loop() {
  const uint32_t now = millis();
  policy.tick(now);
  if (policy.failed()) { publish(); return; }
  if (pending && uint32_t(now - requestedAt) >= 750) {
    float a = 0, b = 0;
    const bool first = readTemperature(0, a);
    const bool second = readTemperature(1, b);
    policy.sample(now, a, b, first && second);
    if (first && second) {
      temperatures[0].store(static_cast<int16_t>(a * 100));
      temperatures[1].store(static_cast<int16_t>(b * 100));
    }
    pending = false;
    nextAt = now;
  } else if (!pending && uint32_t(now - nextAt) >= 250) {
    requestConversion(now);
  }
  publish();
}
#endif
