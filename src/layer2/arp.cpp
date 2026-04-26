#include "arp.hpp"
#include "ethernet.hpp"
#include <cstring>
#include <arpa/inet.h>

void ArpBuilder::parseIPv4(const std::string& ipStr, uint8_t out[4]) {
  struct in_addr addr;
  inet_pton(AF_INET, ipStr.c_str(), &addr);
  memcpy(out, &addr.s_addr, 4);
}

std::vector<uint8_t> ArpBuilder::buildRequest(
  const std::string& senderMAC,
  const std::string& senderIP,
  const std::string& targetIP)
{
  ArpHeader arp;
  memset(&arp, 0, sizeof(arp));
  arp.hwType    = htons(1);     // Ethernet
  arp.protoType   = htons(0x0800);  // IPv4
  arp.hwAddrLen   = 6;
  arp.protoAddrLen = 4;
  arp.opcode    = htons(1);     // ARP Request

  EthernetBuilder::parseMAC(senderMAC, arp.senderMAC);
  parseIPv4(senderIP, arp.senderIP);
  memset(arp.targetMAC, 0x00, 6);   // Unknown target MAC
  parseIPv4(targetIP, arp.targetIP);

  std::vector<uint8_t> arpPayload(sizeof(ArpHeader));
  memcpy(arpPayload.data(), &arp, sizeof(ArpHeader));

  // Wrap in Ethernet frame with broadcast destination
  return EthernetBuilder::buildFrame(senderMAC, "ff:ff:ff:ff:ff:ff", 0x0806, arpPayload);
}

std::vector<uint8_t> ArpBuilder::buildReply(
  const std::string& senderMAC,
  const std::string& senderIP,
  const std::string& targetMAC,
  const std::string& targetIP)
{
  ArpHeader arp;
  memset(&arp, 0, sizeof(arp));
  arp.hwType    = htons(1);
  arp.protoType   = htons(0x0800);
  arp.hwAddrLen   = 6;
  arp.protoAddrLen = 4;
  arp.opcode    = htons(2);     // ARP Reply

  EthernetBuilder::parseMAC(senderMAC, arp.senderMAC);
  parseIPv4(senderIP, arp.senderIP);
  EthernetBuilder::parseMAC(targetMAC, arp.targetMAC);
  parseIPv4(targetIP, arp.targetIP);

  std::vector<uint8_t> arpPayload(sizeof(ArpHeader));
  memcpy(arpPayload.data(), &arp, sizeof(ArpHeader));

  return EthernetBuilder::buildFrame(senderMAC, targetMAC, 0x0806, arpPayload);
}
