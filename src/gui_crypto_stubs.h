// TRAAITT GUI Compatibility Stubs for crypto and tools namespaces
// Avoids conflicts with TRAAITT core crypto headers

#pragma once

#include <string>
#include <cstdint>
#include <cstring>

namespace crypto {

// Hash structure (256-bit = 32 bytes)
struct hash {
    uint8_t data[32];

    hash() { std::memset(data, 0, 32); }

    bool operator==(const hash& other) const {
        return std::memcmp(data, other.data, 32) == 0;
    }

    bool operator!=(const hash& other) const {
        return !(*this == other);
    }
};

} // namespace crypto

namespace tools {

// SHA256 hash computation stub (void version for updater)
inline void sha256sum(const uint8_t* data, size_t size, crypto::hash& hash) {
    // Stub implementation - zero hash
    std::memset(hash.data, 0, 32);
}

} // namespace tools
