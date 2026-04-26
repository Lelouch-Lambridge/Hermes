#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct IPv4Header {
  uint8_t  verIHL;
  uint8_t  tos;
  uint16_t totalLength;
  uint16_t identification;
  uint16_t flagsFragOffset;
  uint8_t  ttl;
  uint8_t  protocol;
  uint16_t headerChecksum;
  uint32_t srcAddr;
  uint32_t dstAddr;
} __attribute__((packed));

class IpBuilder {
public:
  // Build a basic IPv4 packet with payload
  static std::vector<uint8_t> buildPacket(
    const std::string& srcIP,
    const std::string& dstIP,
    uint8_t protocol,
    const std::vector<uint8_t>& payload,
    uint8_t ttl = 64);

  // Build a fragmented IP packet for stress testing
  static std::vector<uint8_t> buildFragmented(
    const std::string& srcIP,
    const std::string& dstIP,
    uint32_t totalSize);

  // Fill an IPv4Header struct and compute checksum
  static void fillHeader(
    IPv4Header& hdr,
    const std::string& srcIP,
    const std::string& dstIP,
    uint8_t protocol,
    uint16_t totalLen,
    uint8_t ttl = 64,
    uint16_t id = 0,
    uint16_t flagsFrag = 0);
};
