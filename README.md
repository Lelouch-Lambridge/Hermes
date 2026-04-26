# Hermes — Multi-Layer OSI Network Load Tester

> Named after the Greek messenger god — Hermes delivers packets at every layer of the stack.

A high-performance, multi-threaded network load testing tool written in C/C++ that operates at **OSI Layers 2, 3, and 4** using raw sockets and packet crafting. Inspired by [Papy](https://github.com/noahpop77/Papy/).

## Quick Start

```bash
# Build
make

# Layer 4: SYN flood test (on your own infrastructure!)
sudo ./bin/hermes --layer 4 --mode syn-flood --target 192.168.1.100 --port 80 --iface en0 --threads 4 --count 1000

# Layer 3: ICMP flood
sudo ./bin/hermes --layer 3 --mode icmp-flood --target 192.168.1.100 --iface en0 --threads 8 --count 5000

# Layer 2: ARP flood
sudo ./bin/hermes --layer 2 --mode arp-flood --iface en0 --target-mac ff:ff:ff:ff:ff:ff --count 10000
```

## Supported Modes

| Layer | Mode | Description |
|-------|------|-------------|
| 2 | `arp-flood` | Flood ARP requests to overflow CAM tables |
| 2 | `mac-flood` | Random source MAC Ethernet frames |
| 2 | `custom-frame` | Send custom Ethernet frames |
| 3 | `icmp-flood` | ICMP Echo Request flood |
| 3 | `ip-frag` | IP fragmentation stress test |
| 3 | `ping-of-death` | Oversized fragmented ICMP |
| 4 | `syn-flood` | TCP SYN flood (half-open connections) |
| 4 | `udp-flood` | UDP datagram flood |
| 4 | `tcp-rst` | TCP RST injection |
| 4 | `tcp-fin` | TCP FIN flood |

## Documentation

See [docs/OUTLINE.md](docs/OUTLINE.md) for the full architecture, testing guide, and design decisions.

## ⚠️ Disclaimer

**For authorized testing only.** Only use on networks and systems you own or have explicit written permission to test.

## License

Apache-2.0
