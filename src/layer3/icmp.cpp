#include "icmp.hpp"
#include "ip.hpp"
#include "../utils/checksum.hpp"
#include <cstring>
#include <arpa/inet.h>

std::vector<uint8_t> IcmpBuilder::buildEchoRequest(
  const std::string& srcIP,
  const std::string& dstIP,
  uint16_t id,
  uint16_t seq)
{
  // Build ICMP payload
  IcmpHeader icmp;
  memset(&icmp, 0, sizeof(icmp));
  icmp.type    = 8;  // Echo Request
  icmp.code    = 0;
  icmp.checksum  = 0;
  icmp.identifier  = htons(id);
  icmp.sequenceNum = htons(seq);

  // Add 56 bytes of data (standard ping size)
  std::vector<uint8_t> icmpPayload(sizeof(IcmpHeader) + 56);
  memcpy(icmpPayload.data(), &icmp, sizeof(IcmpHeader));
  for (int i = 0; i < 56; i++) {
    icmpPayload[sizeof(IcmpHeader) + i] = static_cast<uint8_t>(i);
  }

  // Compute ICMP checksum over entire ICMP message
  uint16_t cksum = Checksum::ipChecksum(
    reinterpret_cast<uint16_t*>(icmpPayload.data()),
    icmpPayload.size());
  // Write checksum back into payload
  icmpPayload[2] = cksum & 0xFF;
  icmpPayload[3] = (cksum >> 8) & 0xFF;

  // Wrap in IP packet
  return IpBuilder::buildPacket(srcIP, dstIP, IPPROTO_ICMP, icmpPayload);
}

std::vector<uint8_t> IcmpBuilder::buildOversized(
  const std::string& srcIP,
  const std::string& dstIP,
  uint32_t payloadSize)
{
  // Cap at max IP payload to avoid local issues
  if (payloadSize > 65500) payloadSize = 65500;

  IcmpHeader icmp;
  memset(&icmp, 0, sizeof(icmp));
  icmp.type    = 8;
  icmp.code    = 0;
  icmp.checksum  = 0;
  icmp.identifier  = htons(0xDEAD);
  icmp.sequenceNum = htons(0xBEEF);

  std::vector<uint8_t> icmpPayload(sizeof(IcmpHeader) + payloadSize);
  memcpy(icmpPayload.data(), &icmp, sizeof(IcmpHeader));
  for (uint32_t i = 0; i < payloadSize; i++) {
    icmpPayload[sizeof(IcmpHeader) + i] = static_cast<uint8_t>(i & 0xFF);
  }

  uint16_t cksum = Checksum::ipChecksum(
    reinterpret_cast<uint16_t*>(icmpPayload.data()),
    icmpPayload.size());
  icmpPayload[2] = cksum & 0xFF;
  icmpPayload[3] = (cksum >> 8) & 0xFF;

  return IpBuilder::buildPacket(srcIP, dstIP, IPPROTO_ICMP, icmpPayload);
}
