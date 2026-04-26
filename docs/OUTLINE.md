# Hermes — Multi-Layer OSI Load Tester

> Named after the Greek messenger god — Hermes delivers packets at every layer of the network stack.

---

## 1. Project Overview

Hermes is a high-performance, multi-threaded network load testing tool written in C/C++ that operates at **OSI Layers 2, 3, and 4**. Inspired by [Papy](https://github.com/noahpop77/Papy/) (an application-layer HTTP load tester), Hermes goes deeper into the network stack using **raw sockets** and **packet crafting** to stress-test network infrastructure, firewalls, switches, NICs, and kernel network stacks.

| OSI Layer | Name  | What Hermes Does        |
|-----------|-------------|-------------------------------------------------------------------------|
| Layer 2   | Data Link   | Crafts raw Ethernet frames (ARP floods, MAC floods, custom frames)  |
| Layer 3   | Network   | Crafts raw IP packets (ICMP floods, IP fragmentation, spoofed sources)  |
| Layer 4   | Transport   | Crafts TCP/UDP segments (SYN floods, UDP floods, TCP RST attacks)   |

---

## 2. Architecture

```
Hermes/
├── bin/    # Compiled binary output
├── docs/     # Documentation & outline
│   └── OUTLINE.md
├── src/
│   ├── main.cpp  # Entry point, CLI parsing, mode dispatch
│   ├── core/
│   │   ├── engine.hpp  # Thread pool & packet dispatch engine
│   │   ├── engine.cpp
│   │   ├── config.hpp  # Global config struct (parsed from CLI)
│   │   └── config.cpp
│   ├── layer2/
│   │   ├── ethernet.hpp  # Ethernet frame builder
│   │   ├── ethernet.cpp
│   │   ├── arp.hpp   # ARP packet builder
│   │   └── arp.cpp
│   ├── layer3/
│   │   ├── ip.hpp  # IPv4 packet builder
│   │   ├── ip.cpp
│   │   ├── icmp.hpp  # ICMP packet builder
│   │   └── icmp.cpp
│   ├── layer4/
│   │   ├── tcp.hpp   # TCP segment builder (SYN, RST, FIN, etc.)
│   │   ├── tcp.cpp
│   │   ├── udp.hpp   # UDP datagram builder
│   │   └── udp.cpp
│   └── utils/
│   ├── checksum.hpp  # IP/TCP/UDP checksum computation
│   ├── checksum.cpp
│   ├── random.hpp  # Thread-safe random generation
│   ├── random.cpp
│   ├── cli.hpp   # CLI argument parser
│   └── cli.cpp
├── tests/
│   ├── test_checksum.cpp   # Unit tests for checksum
│   ├── test_packets.cpp  # Unit tests for packet builders
│   └── test_config.cpp   # Unit tests for CLI parsing
├── Makefile  # Build system
├── README.md   # User-facing documentation
├── .gitignore
└── LICENSE
```

---

## 3. What Each Module Does

### 3.1 `main.cpp` — Entry Point
- Parses CLI arguments via `utils/cli`
- Populates a `Config` struct
- Dispatches to the `Engine` which spawns threads and sends packets

### 3.2 `core/engine` — Thread Pool & Dispatch
- Creates N worker threads (user-configurable)
- Each thread runs a tight loop: build packet → send via raw socket → collect stats
- Supports rate limiting (`--rate`), spike (`--spike`), and ramp (`--ramp`) modes
- Aggregates per-thread stats (packets sent, bytes sent, errors) into a live dashboard

### 3.3 `core/config` — Configuration
- Holds all runtime parameters: target IP/MAC, interface, layer mode, thread count, packet count, rate, verbosity, etc.

### 3.4 `layer2/ethernet` — Ethernet Frame Crafter
- Builds raw Ethernet II frames with configurable src/dst MAC, EtherType
- Used as the outer wrapper for all Layer 2 attacks and as the encapsulation for Layer 3 packets when sending via `AF_PACKET`

### 3.5 `layer2/arp` — ARP Packet Crafter
- Builds ARP Request/Reply packets
- Use cases: ARP flood (CAM table overflow), gratuitous ARP (ARP cache poisoning test)

### 3.6 `layer3/ip` — IPv4 Packet Crafter
- Builds IPv4 headers with configurable fields (TTL, protocol, src/dst IP, flags, fragment offset)
- Supports IP source spoofing and IP fragmentation attacks

### 3.7 `layer3/icmp` — ICMP Packet Crafter
- Builds ICMP Echo Request (ping flood), Destination Unreachable, and custom type/code
- Supports Ping of Death (oversized fragmented ICMP)

### 3.8 `layer4/tcp` — TCP Segment Crafter
- Builds TCP segments with configurable flags (SYN, ACK, RST, FIN, PSH, URG)
- Primary use: SYN flood (half-open connection exhaustion)
- Supports TCP RST injection testing

### 3.9 `layer4/udp` — UDP Datagram Crafter
- Builds UDP datagrams with configurable src/dst ports and payload
- Primary use: UDP flood, DNS amplification payload testing

### 3.10 `utils/checksum` — Checksum Engine
- Computes RFC 1071 Internet checksum for IP headers
- Computes TCP/UDP pseudo-header checksums

### 3.11 `utils/random` — Thread-Safe Randomization
- Per-thread random engines (avoids race conditions like Papy discovered)
- Random MAC addresses, random source IPs, random ports, random payloads

### 3.12 `utils/cli` — CLI Argument Parser
- Parses flags like `--layer`, `--mode`, `--target`, `--iface`, `--threads`, `--count`, `--rate`, etc.

---

## 4. CLI Interface Design

```
Usage: hermes [OPTIONS]

Options:
  --layer <2|3|4>   OSI layer to operate on (required)
  --mode <mode>   Attack/test mode (see below)
  --target <ip>   Target IP address (Layer 3/4)
  --target-mac <mac>  Target MAC address (Layer 2)
  --source-ip <ip>  Source IP (default: real IP, or "random" for spoofing)
  --source-mac <mac>  Source MAC (default: real MAC, or "random")
  --iface <name>  Network interface (e.g., eth0, en0)
  --port <num>  Target port (Layer 4)
  --sport <num>   Source port (default: random)
  --threads <num>   Number of worker threads (default: 1)
  --count <num>   Packets per thread (default: 1000)
  --rate <ms>   Delay between packets in ms (default: 0)
  --spike <ms>  Random delay 0..N ms between packets
  --ramp <ms>   Start delay, halving each iteration
  --payload-size <bytes>  Size of random payload (default: 0)
  --verbose   Print per-packet details
  --help    Show this help message

Modes by Layer:
  Layer 2: arp-flood, mac-flood, custom-frame
  Layer 3: icmp-flood, ip-frag, ping-of-death
  Layer 4: syn-flood, udp-flood, tcp-rst, tcp-fin
```

### Example Commands

```bash
# Layer 2: ARP flood on interface en0
sudo ./hermes --layer 2 --mode arp-flood --iface en0 --target-mac ff:ff:ff:ff:ff:ff --count 10000 --threads 4

# Layer 3: ICMP ping flood
sudo ./hermes --layer 3 --mode icmp-flood --target 192.168.1.100 --iface en0 --threads 8 --count 5000

# Layer 4: SYN flood on port 80
sudo ./hermes --layer 4 --mode syn-flood --target 192.168.1.100 --port 80 --iface en0 --threads 16 --count 10000 --source-ip random

# Layer 4: UDP flood with 512-byte payloads
sudo ./hermes --layer 4 --mode udp-flood --target 192.168.1.100 --port 53 --iface en0 --threads 8 --count 50000 --payload-size 512
```

---

## 5. How to Test

### 5.1 Local Testing (Safe Lab Environment)
| Method | Description |
|--------|-------------|
| **Virtual Network** | Use VirtualBox/VMware with host-only or internal networks. Run Hermes from one VM targeting another. |
| **Network Namespaces (Linux)** | `ip netns` to create isolated network namespaces with veth pairs. Completely safe, no real network impact. |
| **Docker Compose** | Spin up containers on a bridge network. Target container runs `tcpdump` or a simple server. |
| **Loopback + Raw Sockets** | Some tests (Layer 3/4) can target `127.0.0.1` for basic validation. |

### 5.2 Verification Tools
| Tool | Purpose |
|------|---------|
| `tcpdump` | Capture packets on the target to verify correct packet structure |
| `Wireshark` | Deep inspection of crafted packets (verify headers, checksums, flags) |
| `iptables -L -v -n` | Monitor firewall counters to see if packets are hitting rules |
| `netstat -s` | Check kernel network statistics (SYN received, ICMP received, etc.) |
| `ss -s` | Socket statistics — watch SYN_RECV states grow during SYN flood |
| `arp -a` | Verify ARP table changes during ARP flood tests |
| `dmesg` | Check for kernel warnings/drops under load |

### 5.3 Unit Tests
- `test_checksum.cpp` — Verify checksum computation against known-good values
- `test_packets.cpp` — Build packets and verify byte-level correctness
- `test_config.cpp` — Verify CLI parsing edge cases

### 5.4 Integration Tests
```bash
# Terminal 1: Start capture on target
sudo tcpdump -i eth0 -c 100 -w capture.pcap

# Terminal 2: Run Hermes
sudo ./hermes --layer 4 --mode syn-flood --target 192.168.1.100 --port 80 --count 100 --threads 1

# Terminal 1: Analyze
tshark -r capture.pcap -T fields -e tcp.flags.syn -e ip.src | head
```

---

## 6. Use Cases & Utility

### 6.1 Network Infrastructure Stress Testing
- **Switches**: MAC flood to test CAM table limits and failover to hub mode
- **Routers**: IP fragment reassembly stress, ICMP handling capacity
- **Firewalls**: SYN flood to test SYN cookie implementation, connection table limits
- **Load Balancers**: Verify behavior under massive connection attempts

### 6.2 Security Posture Validation
- Verify that IDS/IPS systems detect and alert on SYN floods, ARP spoofing, ICMP floods
- Test rate-limiting rules in firewalls
- Validate anti-spoofing filters (BCP38/uRPF)

### 6.3 Kernel & NIC Performance Benchmarking
- Measure packets-per-second (PPS) throughput of a NIC
- Benchmark kernel network stack under various packet sizes
- Test NIC offload features (checksum offload, RSS)

### 6.4 Application Resilience Testing
- Verify that applications handle connection exhaustion gracefully
- Test timeout and retry logic under packet loss conditions
- Validate that services recover after flood subsides

### 6.5 Education & Research
- Learn raw socket programming and packet crafting
- Understand OSI layers hands-on
- Research network protocol behavior under stress

---

## 7. Key Design Decisions (Inspired by Papy)

| Papy Feature | Hermes Equivalent |
|--------------|-------------------|
| Multi-threaded HTTP requests | Multi-threaded raw packet sending |
| `--threads`, `--count`, `--rate` | Same flags, same semantics |
| `--spike` (random delay) | Same — chaotic traffic simulation |
| `--ramp` (accelerating rate) | Same — gradual load increase |
| `--verbose` | Same — per-packet output |
| `--payload` (JSON body) | `--payload-size` (random bytes) + `--mode` (packet type) |
| Per-thread random engines | Per-thread `mt19937` to avoid race conditions |
| Live statistics dashboard | Live PPS, total packets, errors, bytes/sec |
| Makefile build system | Same — simple `make` / `make rebuild` |

---

## 8. Platform Notes

- **Linux**: Full support. `AF_PACKET` for Layer 2, `SOCK_RAW` for Layer 3/4. Requires `sudo` or `CAP_NET_RAW`.
- **macOS**: Partial support. Layer 2 via BPF (`/dev/bpf*`). Layer 3/4 via `SOCK_RAW`. Some limitations on IP_HDRINCL.
- **Requires root/sudo**: Raw sockets require elevated privileges on all platforms.

---

## 9. Legal Disclaimer

⚠️ **Hermes is intended for authorized testing only.** Only use this tool on networks and systems you own or have explicit written permission to test. Unauthorized use of network load testing tools is illegal in most jurisdictions. The authors assume no liability for misuse.
