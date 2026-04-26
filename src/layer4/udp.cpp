#include "udp.hpp"
#include "../layer3/ip.hpp"
#include "../utils/checksum.hpp"
#include <cstring>
#include <arpa/inet.h>

std::vector<uint8_t> UdpBuilder::buildDatagram(
  const std::string& srcIP,
  const std::string& dstIP,
  uint16_t srcPort,
  uint16_t dstPort,
  const std::vector<uint8_t>& payload)
{
  uint16_t udpLen = sizeof(UdpHeader) + payload.size();

  UdpHeader udp;
  memset(&udp, 0, sizeof(udp));
  udp.srcPort  = htons(srcPort);
  udp.dstPort  = htons(dstPort);
  udp.length   = htons(udpLen);
  udp.checksum = 0;

  // Build UDP segment: header + payload
  std::vector<uint8_t> udpSegment(udpLen);
  memcpy(udpSegment.data(), &udp, sizeof(UdpHeader));
  if (!payload.empty()) {
    memcpy(udpSegment.data() + sizeof(UdpHeader),
         payload.data(), payload.size());
  }

  // Compute UDP checksum with pseudo-header
  uint32_t srcAddr, dstAddr;
  inet_pton(AF_INET, srcIP.c_str(), &srcAddr);
  inet_pton(AF_INET, dstIP.c_str(), &dstAddr);

  uint16_t cksum = Checksum::tcpUdpChecksum(
    srcAddr, dstAddr, IPPROTO_UDP,
    udpSegment.data(), udpLen);

  // Write checksum back (offset 6-7 in UDP header)
  udpSegment[6] = cksum & 0xFF;
  udpSegment[7] = (cksum >> 8) & 0xFF;

  // Wrap in IP packet
  return IpBuilder::buildPacket(srcIP, dstIP, IPPROTO_UDP, udpSegment);
}
