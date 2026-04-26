#include <iostream>
#include <cassert>
#include "../src/layer4/tcp.hpp"
#include "../src/layer4/udp.hpp"
#include "../src/layer3/icmp.hpp"
#include "../src/layer3/ip.hpp"
#include "../src/layer2/arp.hpp"
#include "../src/layer2/ethernet.hpp"

void testTcpSYN() {
  auto pkt = TcpBuilder::buildSYN("10.0.0.1", "10.0.0.2", 12345, 80);
  // Minimum: 20 (IP) + 20 (TCP) = 40 bytes
  assert(pkt.size() >= 40);
  // Verify IP version nibble
  assert((pkt[0] & 0xF0) == 0x40);
  // Verify protocol = TCP (6)
  assert(pkt[9] == 6);
  std::cout << "[PASS] TCP SYN: size=" << pkt.size() << " bytes\n";
}

void testTcpRST() {
  auto pkt = TcpBuilder::buildRST("10.0.0.1", "10.0.0.2", 12345, 80);
  assert(pkt.size() >= 40);
  assert(pkt[9] == 6);
  std::cout << "[PASS] TCP RST: size=" << pkt.size() << " bytes\n";
}

void testUdpDatagram() {
  std::vector<uint8_t> payload = {0xDE, 0xAD, 0xBE, 0xEF};
  auto pkt = UdpBuilder::buildDatagram("10.0.0.1", "10.0.0.2", 5000, 53, payload);
  // 20 (IP) + 8 (UDP) + 4 (payload) = 32 bytes
  assert(pkt.size() >= 32);
  assert(pkt[9] == 17); // UDP protocol
  std::cout << "[PASS] UDP datagram: size=" << pkt.size() << " bytes\n";
}

void testIcmpEcho() {
  auto pkt = IcmpBuilder::buildEchoRequest("10.0.0.1", "10.0.0.2", 1, 1);
  // 20 (IP) + 8 (ICMP hdr) + 56 (data) = 84 bytes
  assert(pkt.size() >= 84);
  assert(pkt[9] == 1); // ICMP protocol
  std::cout << "[PASS] ICMP Echo: size=" << pkt.size() << " bytes\n";
}

void testArpRequest() {
  auto pkt = ArpBuilder::buildRequest("aa:bb:cc:dd:ee:ff", "192.168.1.1", "192.168.1.2");
  // Ethernet(14) + ARP(28) = 42, padded to 60
  assert(pkt.size() >= 42);
  std::cout << "[PASS] ARP Request: size=" << pkt.size() << " bytes\n";
}

void testEthernetFrame() {
  std::vector<uint8_t> payload = {0x01, 0x02, 0x03};
  auto frame = EthernetBuilder::buildFrame("aa:bb:cc:dd:ee:ff", "11:22:33:44:55:66", 0x0800, payload);
  // 14 (header) + 3 (payload) = 17, padded to 60
  assert(frame.size() >= 60);
  std::cout << "[PASS] Ethernet frame: size=" << frame.size() << " bytes\n";
}

int main() {
  std::cout << "=== Packet Builder Tests ===\n";
  testTcpSYN();
  testTcpRST();
  testUdpDatagram();
  testIcmpEcho();
  testArpRequest();
  testEthernetFrame();
  std::cout << "All packet tests passed!\n";
  return 0;
}
