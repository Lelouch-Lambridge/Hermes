// engine_run.cpp — continuation of engine methods (printSummary, run, getStats)
#include "engine.hpp"
#include <thread>
#include <vector>
#include <iostream>
#include <chrono>

void Engine::printSummary(double elapsedSeconds) {
    uint64_t pkts = m_stats.totalPackets.load();
    uint64_t bytes = m_stats.totalBytes.load();
    uint64_t errs = m_stats.totalErrors.load();
    double pps = (elapsedSeconds > 0) ? pkts / elapsedSeconds : 0;
    double mbps = (elapsedSeconds > 0) ? (bytes * 8.0) / (elapsedSeconds * 1e6) : 0;

    std::cout << "\n\n========== HERMES SUMMARY ==========\n"
              << "  Packets Sent:  " << pkts << "\n"
              << "  Bytes Sent:    " << bytes << "\n"
              << "  Errors:        " << errs << "\n"
              << "  Duration:      " << elapsedSeconds << " s\n"
              << "  Throughput:    " << pps << " pps\n"
              << "  Bandwidth:     " << mbps << " Mbps\n"
              << "====================================\n";
}

void Engine::run() {
    std::cout << "\n"
              << " _  _ ___ ___ __  __ ___ ___\n"
              << "| || | __| _ \\  \\/  | __/ __|\n"
              << "| __ | _||   / |\\/| | _|\\__ \\\n"
              << "|_||_|___|_|_\\_|  |_|___|___/\n\n"
              << "[*] Layer:   " << static_cast<int>(m_config.layer) << "\n"
              << "[*] Target:  " << m_config.targetIP << "\n"
              << "[*] Threads: " << m_config.threadCount << "\n"
              << "[*] Count:   " << m_config.countPerThread << " per thread\n"
              << "[*] Total:   " << (uint64_t)m_config.threadCount * m_config.countPerThread << " packets\n\n";

    auto startTime = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;
    threads.reserve(m_config.threadCount);
    for (uint32_t t = 0; t < m_config.threadCount; t++) {
        threads.emplace_back(&Engine::workerThread, this, t);
    }
    for (auto& th : threads) {
        th.join();
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double>(endTime - startTime).count();
    printSummary(elapsed);
}

StatsSnapshot Engine::getStats() const {
    StatsSnapshot snap;
    snap.totalPackets = m_stats.totalPackets.load();
    snap.totalBytes   = m_stats.totalBytes.load();
    snap.totalErrors  = m_stats.totalErrors.load();
    return snap;
}
