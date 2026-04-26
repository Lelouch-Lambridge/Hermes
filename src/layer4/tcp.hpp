#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct TcpHeader {
  uint16_t srcPort;
  uint16_t dstPort;
  uint32_t seqNum;
  uint32_t ackNum;
  uint8_t  dataOffset;  // upper 4 bits = offset in 32-bit words
  uint8_t  flags;
  uint16_t window;
  uint16_t checksum;
  uint16_t urgentPtr;
} __attribute__((packed));

// TCP flag constants
namespace TcpFlags {
  constexpr uint8_t FIN = 0x01;
  constexpr uint8_t SYN = 0x02;
  constexpr uint8_t RST = 0x04;
  constexpr uint8_t PSH = 0x08;
  constexpr uint8_t ACK = 0x10;
  constexpr uint8_t URG = 0x20;
}

class TcpBuilder {
public:
  // Build a TCP SYN packet wrapped in IP
  static std::vector<uint8_t> buildSYN(
    const std::string& srcIP,
    const std::string& dstIP,
    uint16_t srcPort,
    uint16_t dstPort);

  // Build a TCP RST packet wrapped in IP
  static std::vector<uint8_t> buildRST(
    const std::string& srcIP,
    const std::string& dstIP,
    uint16_t srcPort,
    uint16_t dstPort);

  // Build a TCP FIN packet wrapped in IP
  static std::vector<uint8_t> buildFIN(
    const std::string& srcIP,
    const std::string& dstIP,
    uint16_t srcPort,
    uint16_t dstPort);

  // Generic TCP segment builder
  static std::vector<uint8_t> buildSegment(
    const std::string& srcIP,
    const std::string& dstIP,
    uint16_t srcPort,
    uint16_t dstPort,
    uint8_t flags,
    uint32_t seqNum = 0,
    uint32_t ackNum = 0,
    const std::vector<uint8_t>& payload = {});
};
