#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct EthernetHeader {
  uint8_t  dstMAC[6];
  uint8_t  srcMAC[6];
  uint16_t etherType;
} __attribute__((packed));

class EthernetBuilder {
public:
  static std::vector<uint8_t> buildFrame(
    const std::string& srcMAC,
    const std::string& dstMAC,
    uint16_t etherType,
    const std::vector<uint8_t>& payload);

  static void parseMAC(const std::string& macStr, uint8_t out[6]);
};
