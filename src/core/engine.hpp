#pragma once

#include "config.hpp"
#include <atomic>
#include <cstdint>
#include <vector>
#include <functional>

// Per-thread statistics
struct ThreadStats {
    uint64_t packetsSent    = 0;
    uint64_t bytesSent      = 0;
    uint64_t errors         = 0;
};

// Aggregated statistics across all threads
struct AggregateStats {
    std::atomic<uint64_t> totalPackets{0};
    std::atomic<uint64_t> totalBytes{0};
    std::atomic<uint64_t> totalErrors{0};
};

// Snapshot of stats (copyable, for returning from getStats)
struct StatsSnapshot {
    uint64_t totalPackets = 0;
    uint64_t totalBytes   = 0;
    uint64_t totalErrors  = 0;
};

// The Engine is the core dispatcher.
// It creates worker threads, each of which:
//   1. Opens a raw socket appropriate for the layer
//   2. Builds packets according to the mode
//   3. Sends packets in a tight loop with optional rate limiting
//   4. Reports statistics
class Engine {
public:
    explicit Engine(const Config& config);
    ~Engine();

    // Run the load test — blocks until all threads complete
    void run();

    // Get final aggregated stats as a copyable snapshot
    StatsSnapshot getStats() const;

private:
    Config          m_config;
    AggregateStats  m_stats;

    // Worker function executed by each thread
    void workerThread(uint32_t threadId);

    // Create a raw socket for the configured layer
    int createRawSocket();

    // Apply rate limiting between packets
    void applyDelay(uint64_t packetIndex);

    // Print live statistics
    void printLiveStats();

    // Print final summary
    void printSummary(double elapsedSeconds);
};
