#pragma once
#include <cstdint>
#include <cstddef>

class Checksum {
public:
  // RFC 1071 Internet Checksum for IP headers
  static uint16_t ipChecksum(const uint16_t* data, size_t len);

  // TCP/UDP checksum with pseudo-header
  static uint16_t tcpUdpChecksum(
    uint32_t srcAddr,
    uint32_t dstAddr,
    uint8_t protocol,
    const uint8_t* data,
    size_t len);
};
