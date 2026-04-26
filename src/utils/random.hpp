#pragma once
#include <cstdint>
#include <string>
#include <vector>

// Thread-safe random generation utilities.
// Each call uses thread_local engines to avoid race conditions.
class HermesRandom {
public:
  // Random integer in [min, max]
  static uint32_t randomUint32(uint32_t min, uint32_t max);

  // Random port in ephemeral range [1024, 65535]
  static uint16_t randomPort();

  // Random IPv4 address string (avoids 0.x.x.x and 127.x.x.x)
  static std::string randomIPv4();

  // Random MAC address string (locally administered, unicast)
  static std::string randomMAC();

  // Random payload of N bytes
  static std::vector<uint8_t> randomPayload(uint32_t size);
};
