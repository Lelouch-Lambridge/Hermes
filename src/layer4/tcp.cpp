#include "tcp.hpp"
#include "../layer3/ip.hpp"
#include "../utils/checksum.hpp"
#include <cstring>
#include <arpa/inet.h>

std::vector<uint8_t> TcpBuilder::buildSegment(
  const std::string& srcIP,
  const std::string& dstIP,
  uint16_t srcPort,
  uint16_t dstPort,
  uint8_t flags,
  uint32_t seqNum,
  uint32_t ackNum,
  const std::vector<uint8_t>& payload)
{
  TcpHeader tcp;
  memset(&tcp, 0, sizeof(tcp));
  tcp.srcPort  = htons(srcPort);
  tcp.dstPort  = htons(dstPort);
  tcp.seqNum   = htonl(seqNum);
  tcp.ackNum   = htonl(ackNum);
  tcp.dataOffset = 0x50;  // 5 words = 20 bytes, no options
  tcp.flags    = flags;
  tcp.window   = htons(65535);
  tcp.checksum   = 0;
  tcp.urgentPtr  = 0;

  // Build pseudo-header + TCP header + payload for checksum
  size_t tcpLen = sizeof(TcpHeader) + payload.size();
  std::vector<uint8_t> tcpSegment(tcpLen);
  memcpy(tcpSegment.data(), &tcp, sizeof(TcpHeader));
  if (!payload.empty()) {
    memcpy(tcpSegment.data() + sizeof(TcpHeader),
         payload.data(), payload.size());
  }

  // Compute TCP checksum with pseudo-header
  uint32_t srcAddr, dstAddr;
  inet_pton(AF_INET, srcIP.c_str(), &srcAddr);
  inet_pton(AF_INET, dstIP.c_str(), &dstAddr);

  uint16_t cksum = Checksum::tcpUdpChecksum(
    srcAddr, dstAddr, IPPROTO_TCP,
    tcpSegment.data(), tcpLen);

  // Write checksum back
  tcpSegment[16] = cksum & 0xFF;
  tcpSegment[17] = (cksum >> 8) & 0xFF;

  // Wrap in IP packet
  return IpBuilder::buildPacket(srcIP, dstIP, IPPROTO_TCP, tcpSegment);
}

std::vector<uint8_t> TcpBuilder::buildSYN(
  const std::string& srcIP,
  const std::string& dstIP,
  uint16_t srcPort,
  uint16_t dstPort)
{
  return buildSegment(srcIP, dstIP, srcPort, dstPort, TcpFlags::SYN);
}

std::vector<uint8_t> TcpBuilder::buildRST(
  const std::string& srcIP,
  const std::string& dstIP,
  uint16_t srcPort,
  uint16_t dstPort)
{
  return buildSegment(srcIP, dstIP, srcPort, dstPort, TcpFlags::RST);
}

std::vector<uint8_t> TcpBuilder::buildFIN(
  const std::string& srcIP,
  const std::string& dstIP,
  uint16_t srcPort,
  uint16_t dstPort)
{
  return buildSegment(srcIP, dstIP, srcPort, dstPort, TcpFlags::FIN);
}
