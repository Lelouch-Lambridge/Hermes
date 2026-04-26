#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct IcmpHeader {
  uint8_t  type;
  uint8_t  code;
  uint16_t checksum;
  uint16_t identifier;
  uint16_t sequenceNum;
} __attribute__((packed));

class IcmpBuilder {
public:
  // Build ICMP Echo Request wrapped in an IP packet
  static std::vector<uint8_t> buildEchoRequest(
    const std::string& srcIP,
    const std::string& dstIP,
    uint16_t id,
    uint16_t seq);

  // Build oversized ICMP for ping-of-death simulation
  static std::vector<uint8_t> buildOversized(
    const std::string& srcIP,
    const std::string& dstIP,
    uint32_t payloadSize);
};
