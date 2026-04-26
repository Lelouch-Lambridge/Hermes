#include "random.hpp"
#include <random>
#include <sstream>
#include <iomanip>

// Thread-local random engine to avoid race conditions
static thread_local std::mt19937 tl_rng(std::random_device{}());

uint32_t HermesRandom::randomUint32(uint32_t min, uint32_t max) {
  std::uniform_int_distribution<uint32_t> dist(min, max);
  return dist(tl_rng);
}

uint16_t HermesRandom::randomPort() {
  return static_cast<uint16_t>(randomUint32(1024, 65535));
}

std::string HermesRandom::randomIPv4() {
  // Avoid 0.x.x.x, 127.x.x.x, and multicast/broadcast
  uint8_t a = static_cast<uint8_t>(randomUint32(1, 223));
  if (a == 127) a = 128;
  uint8_t b = static_cast<uint8_t>(randomUint32(0, 255));
  uint8_t c = static_cast<uint8_t>(randomUint32(0, 255));
  uint8_t d = static_cast<uint8_t>(randomUint32(1, 254));

  std::ostringstream oss;
  oss << (int)a << "." << (int)b << "." << (int)c << "." << (int)d;
  return oss.str();
}

std::string HermesRandom::randomMAC() {
  std::ostringstream oss;
  for (int i = 0; i < 6; i++) {
    uint8_t byte = static_cast<uint8_t>(randomUint32(0, 255));
    if (i == 0) {
      byte &= 0xFE;  // unicast
      byte |= 0x02;  // locally administered
    }
    if (i > 0) oss << ":";
    oss << std::hex << std::setfill('0') << std::setw(2) << (int)byte;
  }
  return oss.str();
}

std::vector<uint8_t> HermesRandom::randomPayload(uint32_t size) {
  std::vector<uint8_t> payload(size);
  std::uniform_int_distribution<int> dist(0, 255);
  for (uint32_t i = 0; i < size; i++) {
    payload[i] = static_cast<uint8_t>(dist(tl_rng));
  }
  return payload;
}
