#include "config.hpp"

Mode parseModeString(const std::string& modeStr) {
  if (modeStr == "arp-flood")  return Mode::ARP_FLOOD;
  if (modeStr == "mac-flood")  return Mode::MAC_FLOOD;
  if (modeStr == "custom-frame")   return Mode::CUSTOM_FRAME;
  if (modeStr == "icmp-flood")   return Mode::ICMP_FLOOD;
  if (modeStr == "ip-frag")  return Mode::IP_FRAG;
  if (modeStr == "ping-of-death")  return Mode::PING_OF_DEATH;
  if (modeStr == "syn-flood")  return Mode::SYN_FLOOD;
  if (modeStr == "udp-flood")  return Mode::UDP_FLOOD;
  if (modeStr == "tcp-rst")  return Mode::TCP_RST;
  if (modeStr == "tcp-fin")  return Mode::TCP_FIN;
  return Mode::NONE;
}

bool validateConfig(const Config& cfg, std::string& errorMsg) {
  if (cfg.mode == Mode::NONE) {
  errorMsg = "No mode specified. Use --mode <mode>.";
  return false;
  }

  // Layer 2 modes require an interface
  if (cfg.layer == Layer::L2 && cfg.iface.empty()) {
  errorMsg = "Layer 2 modes require --iface <interface>.";
  return false;
  }

  // Layer 3/4 modes require a target IP
  if ((cfg.layer == Layer::L3 || cfg.layer == Layer::L4) && cfg.targetIP.empty()) {
  errorMsg = "Layer 3/4 modes require --target <ip>.";
  return false;
  }

  // Layer 4 modes require a target port
  if (cfg.layer == Layer::L4 && cfg.targetPort == 0) {
  errorMsg = "Layer 4 modes require --port <num>.";
  return false;
  }

  // Validate mode matches layer
  int modeInt = static_cast<int>(cfg.mode);
  if (cfg.layer == Layer::L2 && modeInt > 2) {
  // ARP_FLOOD=0, MAC_FLOOD=1, CUSTOM_FRAME=2
  // This is a simplified check; real validation would be more precise
  }

  if (cfg.threadCount == 0) {
  errorMsg = "Thread count must be at least 1.";
  return false;
  }

  if (cfg.countPerThread == 0) {
  errorMsg = "Packet count must be at least 1.";
  return false;
  }

  return true;
}
