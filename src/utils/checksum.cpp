#include "checksum.hpp"
#include <vector>
#include <arpa/inet.h>
#include <cstring>

uint16_t Checksum::ipChecksum(const uint16_t* data, size_t len) {
    uint32_t sum = 0;
    const uint16_t* ptr = data;
    size_t remaining = len;

    while (remaining > 1) {
        sum += *ptr++;
        remaining -= 2;
    }

    // Handle odd byte
    if (remaining == 1) {
        uint16_t last = 0;
        memcpy(&last, ptr, 1);
        sum += last;
    }

    // Fold 32-bit sum into 16 bits
    while (sum >> 16) {
        sum = (sum & 0xFFFF) + (sum >> 16);
    }

    return static_cast<uint16_t>(~sum);
}

uint16_t Checksum::tcpUdpChecksum(
    uint32_t srcAddr,
    uint32_t dstAddr,
    uint8_t protocol,
    const uint8_t* data,
    size_t len)
{
    // Build pseudo-header
    struct PseudoHeader {
        uint32_t srcAddr;
        uint32_t dstAddr;
        uint8_t  zero;
        uint8_t  protocol;
        uint16_t length;
    } __attribute__((packed));

    PseudoHeader ph;
    ph.srcAddr  = srcAddr;
    ph.dstAddr  = dstAddr;
    ph.zero     = 0;
    ph.protocol = protocol;
    ph.length   = htons(static_cast<uint16_t>(len));

    // Concatenate pseudo-header + data
    size_t totalLen = sizeof(PseudoHeader) + len;
    std::vector<uint8_t> buf(totalLen);
    memcpy(buf.data(), &ph, sizeof(PseudoHeader));
    memcpy(buf.data() + sizeof(PseudoHeader), data, len);

    return ipChecksum(
        reinterpret_cast<const uint16_t*>(buf.data()), totalLen);
}
