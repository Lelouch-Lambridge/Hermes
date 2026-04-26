#include <iostream>
#include <cassert>
#include "../src/core/config.hpp"

void testParseModeString() {
  assert(parseModeString("syn-flood") == Mode::SYN_FLOOD);
  assert(parseModeString("udp-flood") == Mode::UDP_FLOOD);
  assert(parseModeString("arp-flood") == Mode::ARP_FLOOD);
  assert(parseModeString("mac-flood") == Mode::MAC_FLOOD);
  assert(parseModeString("icmp-flood") == Mode::ICMP_FLOOD);
  assert(parseModeString("tcp-rst") == Mode::TCP_RST);
  assert(parseModeString("tcp-fin") == Mode::TCP_FIN);
  assert(parseModeString("ip-frag") == Mode::IP_FRAG);
  assert(parseModeString("ping-of-death") == Mode::PING_OF_DEATH);
  assert(parseModeString("custom-frame") == Mode::CUSTOM_FRAME);
  assert(parseModeString("invalid") == Mode::NONE);
  assert(parseModeString("") == Mode::NONE);
  std::cout << "[PASS] parseModeString: all modes parsed correctly\n";
}

void testValidateConfig() {
  std::string err;

  // Missing mode
  Config c1;
  c1.mode = Mode::NONE;
  assert(!validateConfig(c1, err));
  std::cout << "[PASS] validateConfig: rejects missing mode\n";

  // Layer 3 without target IP
  Config c2;
  c2.layer = Layer::L3;
  c2.mode = Mode::ICMP_FLOOD;
  c2.targetIP = "";
  assert(!validateConfig(c2, err));
  std::cout << "[PASS] validateConfig: rejects L3 without target IP\n";

  // Valid Layer 4 config
  Config c3;
  c3.layer = Layer::L4;
  c3.mode = Mode::SYN_FLOOD;
  c3.targetIP = "192.168.1.1";
  c3.targetPort = 80;
  c3.threadCount = 4;
  c3.countPerThread = 100;
  assert(validateConfig(c3, err));
  std::cout << "[PASS] validateConfig: accepts valid L4 config\n";

  // Zero threads
  Config c4;
  c4.mode = Mode::SYN_FLOOD;
  c4.layer = Layer::L4;
  c4.targetIP = "10.0.0.1";
  c4.targetPort = 80;
  c4.threadCount = 0;
  assert(!validateConfig(c4, err));
  std::cout << "[PASS] validateConfig: rejects zero threads\n";
}

int main() {
  std::cout << "=== Config Tests ===\n";
  testParseModeString();
  testValidateConfig();
  std::cout << "All config tests passed!\n";
  return 0;
}
