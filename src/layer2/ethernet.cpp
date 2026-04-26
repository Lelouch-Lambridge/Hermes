#include "ethernet.hpp"
#include <cstring>
#include <cstdio>
#include <arpa/inet.h>

void EthernetBuilder::parseMAC(const std::string& macStr, uint8_t out[6]) {
  unsigned int bytes[6];
  sscanf(macStr.c_str(), "%02x:%02x:%02x:%02x:%02x:%02x",
       &bytes[0], &bytes[1], &bytes[2],
       &bytes[3], &bytes[4], &bytes[5]);
  for (int i = 0; i < 6; i++) out[i] = static_cast<uint8_t>(bytes[i]);
}

std::vector<uint8_t> EthernetBuilder::buildFrame(
  const std::string& srcMAC,
  const std::string& dstMAC,
  uint16_t etherType,
  const std::vector<uint8_t>& payload)
{
  std::vector<uint8_t> frame(sizeof(EthernetHeader) + payload.size());

  EthernetHeader hdr;
  parseMAC(dstMAC, hdr.dstMAC);
  parseMAC(srcMAC, hdr.srcMAC);
  hdr.etherType = htons(etherType);

  memcpy(frame.data(), &hdr, sizeof(EthernetHeader));
  if (!payload.empty()) {
    memcpy(frame.data() + sizeof(EthernetHeader), payload.data(), payload.size());
  }

  // Pad to minimum Ethernet frame size (64 bytes including FCS)
  while (frame.size() < 60) frame.push_back(0x00);

  return frame;
}
