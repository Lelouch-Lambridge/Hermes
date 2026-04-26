#pragma once

#include <string>
#include <cstdint>

// Supported OSI layers
enum class Layer {
  L2 = 2,
  L3 = 3,
  L4 = 4
};

// Attack/test modes
enum class Mode {
  // Layer 2
  ARP_FLOOD,
  MAC_FLOOD,
  CUSTOM_FRAME,
  // Layer 3
  ICMP_FLOOD,
  IP_FRAG,
  PING_OF_DEATH,
  // Layer 4
  SYN_FLOOD,
  UDP_FLOOD,
  TCP_RST,
  TCP_FIN,
  // Meta
  NONE
};

// Runtime configuration populated from CLI arguments
struct Config {
  Layer   layer     = Layer::L4;
  Mode  mode    = Mode::NONE;

  // Targeting
  std::string targetIP  = "";
  std::string targetMAC   = "ff:ff:ff:ff:ff:ff";
  std::string sourceIP  = "";   // empty = use real IP, "random" = spoof
  std::string sourceMAC   = "";   // empty = use real MAC, "random" = spoof
  std::string iface     = "en0";  // network interface

  // Layer 4 specifics
  uint16_t  targetPort  = 80;
  uint16_t  sourcePort  = 0;  // 0 = random

  // Execution control
  uint32_t  threadCount   = 1;
  uint64_t  countPerThread  = 1000;
  uint32_t  rateMs    = 0;  // delay between packets (ms)
  uint32_t  spikeMs   = 0;  // random delay 0..N ms
  uint32_t  rampMs    = 0;  // start delay, halving each iteration
  uint32_t  payloadSize   = 0;  // random payload bytes

  // Output
  bool  verbose   = false;
  bool  showHelp  = false;
};

// Parse a mode string into the Mode enum
Mode parseModeString(const std::string& modeStr);

// Validate that the config is consistent (e.g., layer matches mode)
bool validateConfig(const Config& cfg, std::string& errorMsg);
