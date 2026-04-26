#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct ArpHeader {
  uint16_t hwType;
  uint16_t protoType;
  uint8_t  hwAddrLen;
  uint8_t  protoAddrLen;
  uint16_t opcode;
  uint8_t  senderMAC[6];
  uint8_t  senderIP[4];
  uint8_t  targetMAC[6];
  uint8_t  targetIP[4];
} __attribute__((packed));

class ArpBuilder {
public:
  // Build an ARP Request wrapped in an Ethernet frame
  static std::vector<uint8_t> buildRequest(
    const std::string& senderMAC,
    const std::string& senderIP,
    const std::string& targetIP);

  // Build an ARP Reply wrapped in an Ethernet frame
  static std::vector<uint8_t> buildReply(
    const std::string& senderMAC,
    const std::string& senderIP,
    const std::string& targetMAC,
    const std::string& targetIP);

private:
  static void parseIPv4(const std::string& ipStr, uint8_t out[4]);
};
