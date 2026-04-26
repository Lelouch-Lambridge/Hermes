#include <iostream>
#include <cassert>
#include <cstring>
#include <arpa/inet.h>
#include "../src/utils/checksum.hpp"

void testIPChecksum() {
  // Known IP header from RFC 1071 example
  // Simple test: checksum of all zeros should be 0xFFFF
  uint16_t zeros[10] = {0};
  uint16_t result = Checksum::ipChecksum(zeros, 20);
  assert(result == 0xFFFF);
  std::cout << "[PASS] ipChecksum: all zeros = 0xFFFF\n";

  // Test with a real IP header
  // Version=4, IHL=5, TotalLen=40, TTL=64, Proto=TCP(6)
  // Src=192.168.1.1, Dst=192.168.1.2
  uint8_t hdr[20] = {
    0x45, 0x00, 0x00, 0x28,  // ver, ihl, tos, total_len
    0x00, 0x01, 0x00, 0x00,  // id, flags+frag
    0x40, 0x06, 0x00, 0x00,  // ttl, proto, checksum=0
    0xC0, 0xA8, 0x01, 0x01,  // src: 192.168.1.1
    0xC0, 0xA8, 0x01, 0x02   // dst: 192.168.1.2
  };
  uint16_t cksum = Checksum::ipChecksum(
    reinterpret_cast<uint16_t*>(hdr), 20);
  // Verify checksum is non-zero
  assert(cksum != 0);
  std::cout << "[PASS] ipChecksum: real header produces non-zero checksum: 0x"
        << std::hex << cksum << std::dec << "\n";

  // Verify: if we put the checksum back and recompute, result should be 0
  hdr[10] = cksum & 0xFF;
  hdr[11] = (cksum >> 8) & 0xFF;
  uint16_t verify = Checksum::ipChecksum(
    reinterpret_cast<uint16_t*>(hdr), 20);
  assert(verify == 0);
  std::cout << "[PASS] ipChecksum: verification pass (recompute = 0)\n";
}

void testTcpUdpChecksum() {
  // Build a minimal UDP segment and verify checksum is non-zero
  uint32_t srcAddr, dstAddr;
  inet_pton(AF_INET, "192.168.1.1", &srcAddr);
  inet_pton(AF_INET, "192.168.1.2", &dstAddr);

  uint8_t udpData[8] = {
    0x04, 0xD2, 0x00, 0x50,  // src=1234, dst=80
    0x00, 0x08, 0x00, 0x00   // len=8, checksum=0
  };

  uint16_t cksum = Checksum::tcpUdpChecksum(
    srcAddr, dstAddr, IPPROTO_UDP, udpData, 8);
  assert(cksum != 0);
  std::cout << "[PASS] tcpUdpChecksum: UDP produces non-zero: 0x"
        << std::hex << cksum << std::dec << "\n";
}

int main() {
  std::cout << "=== Checksum Tests ===\n";
  testIPChecksum();
  testTcpUdpChecksum();
  std::cout << "All checksum tests passed!\n";
  return 0;
}
