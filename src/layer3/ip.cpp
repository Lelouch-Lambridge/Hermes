#include "ip.hpp"
#include "../utils/checksum.hpp"
#include <cstring>
#include <arpa/inet.h>

void IpBuilder::fillHeader(
  IPv4Header& hdr,
  const std::string& srcIP,
  const std::string& dstIP,
  uint8_t protocol,
  uint16_t totalLen,
  uint8_t ttl,
  uint16_t id,
  uint16_t flagsFrag)
{
  memset(&hdr, 0, sizeof(hdr));
  hdr.verIHL     = 0x45;  // IPv4, 5 words (20 bytes)
  hdr.tos      = 0;
  hdr.totalLength  = htons(totalLen);
  hdr.identification = htons(id);
  hdr.flagsFragOffset = htons(flagsFrag);
  hdr.ttl      = ttl;
  hdr.protocol     = protocol;
  hdr.headerChecksum = 0;

  inet_pton(AF_INET, srcIP.c_str(), &hdr.srcAddr);
  inet_pton(AF_INET, dstIP.c_str(), &hdr.dstAddr);

  hdr.headerChecksum = Checksum::ipChecksum(
    reinterpret_cast<uint16_t*>(&hdr), sizeof(IPv4Header));
}

std::vector<uint8_t> IpBuilder::buildPacket(
  const std::string& srcIP,
  const std::string& dstIP,
  uint8_t protocol,
  const std::vector<uint8_t>& payload,
  uint8_t ttl)
{
  uint16_t totalLen = sizeof(IPv4Header) + payload.size();
  std::vector<uint8_t> packet(totalLen);

  IPv4Header hdr;
  fillHeader(hdr, srcIP, dstIP, protocol, totalLen, ttl);

  memcpy(packet.data(), &hdr, sizeof(IPv4Header));
  if (!payload.empty()) {
    memcpy(packet.data() + sizeof(IPv4Header),
         payload.data(), payload.size());
  }
  return packet;
}

std::vector<uint8_t> IpBuilder::buildFragmented(
  const std::string& srcIP,
  const std::string& dstIP,
  uint32_t totalSize)
{
  // Build first fragment with MF (More Fragments) flag set
  uint16_t fragPayloadSize = 1480; // max payload per fragment
  if (totalSize < fragPayloadSize) fragPayloadSize = totalSize;

  uint16_t totalLen = sizeof(IPv4Header) + fragPayloadSize;
  std::vector<uint8_t> packet(totalLen);

  IPv4Header hdr;
  // MF flag = 0x2000, fragment offset = 0
  fillHeader(hdr, srcIP, dstIP, IPPROTO_UDP, totalLen, 64, 0x1234, 0x2000);

  memcpy(packet.data(), &hdr, sizeof(IPv4Header));
  // Fill payload with pattern
  for (uint16_t i = 0; i < fragPayloadSize; i++) {
    packet[sizeof(IPv4Header) + i] = static_cast<uint8_t>(i & 0xFF);
  }
  return packet;
}
