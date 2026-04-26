#include "cli.hpp"
#include <iostream>
#include <cstring>
#include <cstdlib>

Config CliParser::parse(int argc, char* argv[]) {
  Config cfg;

  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];

    if (arg == "--help" || arg == "-h") {
      cfg.showHelp = true;
    } else if (arg == "--layer" && i + 1 < argc) {
      int layer = std::atoi(argv[++i]);
      if (layer == 2) cfg.layer = Layer::L2;
      else if (layer == 3) cfg.layer = Layer::L3;
      else if (layer == 4) cfg.layer = Layer::L4;
    } else if (arg == "--mode" && i + 1 < argc) {
      cfg.mode = parseModeString(argv[++i]);
    } else if (arg == "--target" && i + 1 < argc) {
      cfg.targetIP = argv[++i];
    } else if (arg == "--target-mac" && i + 1 < argc) {
      cfg.targetMAC = argv[++i];
    } else if (arg == "--source-ip" && i + 1 < argc) {
      cfg.sourceIP = argv[++i];
    } else if (arg == "--source-mac" && i + 1 < argc) {
      cfg.sourceMAC = argv[++i];
    } else if (arg == "--iface" && i + 1 < argc) {
      cfg.iface = argv[++i];
    } else if (arg == "--port" && i + 1 < argc) {
      cfg.targetPort = static_cast<uint16_t>(std::atoi(argv[++i]));
    } else if (arg == "--sport" && i + 1 < argc) {
      cfg.sourcePort = static_cast<uint16_t>(std::atoi(argv[++i]));
    } else if (arg == "--threads" && i + 1 < argc) {
      cfg.threadCount = static_cast<uint32_t>(std::atoi(argv[++i]));
    } else if (arg == "--count" && i + 1 < argc) {
      cfg.countPerThread = static_cast<uint64_t>(std::atoll(argv[++i]));
    } else if (arg == "--rate" && i + 1 < argc) {
      cfg.rateMs = static_cast<uint32_t>(std::atoi(argv[++i]));
    } else if (arg == "--spike" && i + 1 < argc) {
      cfg.spikeMs = static_cast<uint32_t>(std::atoi(argv[++i]));
    } else if (arg == "--ramp" && i + 1 < argc) {
      cfg.rampMs = static_cast<uint32_t>(std::atoi(argv[++i]));
    } else if (arg == "--payload-size" && i + 1 < argc) {
      cfg.payloadSize = static_cast<uint32_t>(std::atoi(argv[++i]));
    } else if (arg == "--verbose" || arg == "-v") {
      cfg.verbose = true;
    } else {
      std::cerr << "[!] Unknown argument: " << arg << "\n";
    }
  }

  return cfg;
}

void CliParser::printHelp() {
  std::cout <<
    "Usage: hermes [OPTIONS]\n\n"
    "Options:\n"
    "  --layer <2|3|4>     OSI layer (required)\n"
    "  --mode <mode>       Attack/test mode (see below)\n"
    "  --target <ip>       Target IP address (L3/L4)\n"
    "  --target-mac <mac>    Target MAC address (L2)\n"
    "  --source-ip <ip>    Source IP (\"random\" to spoof)\n"
    "  --source-mac <mac>    Source MAC (\"random\" to spoof)\n"
    "  --iface <name>      Network interface (e.g. en0)\n"
    "  --port <num>      Target port (L4)\n"
    "  --sport <num>       Source port (default: random)\n"
    "  --threads <num>     Worker threads (default: 1)\n"
    "  --count <num>       Packets per thread (default: 1000)\n"
    "  --rate <ms>       Delay between packets in ms\n"
    "  --spike <ms>      Random delay 0..N ms\n"
    "  --ramp <ms>       Start delay, halving each send\n"
    "  --payload-size <bytes>  Random payload size\n"
    "  --verbose, -v       Per-packet output\n"
    "  --help, -h        Show this help\n\n"
    "Modes:\n"
    "  Layer 2: arp-flood, mac-flood, custom-frame\n"
    "  Layer 3: icmp-flood, ip-frag, ping-of-death\n"
    "  Layer 4: syn-flood, udp-flood, tcp-rst, tcp-fin\n\n"
    "Examples:\n"
    "  sudo ./hermes --layer 4 --mode syn-flood --target 192.168.1.100 "
    "--port 80 --threads 4 --count 1000\n"
    "  sudo ./hermes --layer 3 --mode icmp-flood --target 192.168.1.100 "
    "--threads 8 --count 5000\n"
    "  sudo ./hermes --layer 2 --mode arp-flood --iface en0 "
    "--target-mac ff:ff:ff:ff:ff:ff --count 10000\n\n"
    "WARNING: For authorized testing only.\n";
}
