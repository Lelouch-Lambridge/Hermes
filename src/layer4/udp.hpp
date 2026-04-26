#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct UdpHeader {
  uint16_t srcPort;
  uint16_t dstPort;
  uint16_t length;
  uint16_t checksum;
} __attribute__((packed));

class UdpBuilder {
public:
  // Build a UDP datagram wrapped in an IP packet
  static std::vector<uint8_t> buildDatagram(
    const std::string& srcIP,
    const std::string& dstIP,
    uint16_t srcPort,
    uint16_t dstPort,
    const std::vector<uint8_t>& payload);
};
