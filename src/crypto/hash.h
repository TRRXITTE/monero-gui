// TRAAITT Compatibility Stub for crypto/hash.h
// Minimal cryptographic hash stubs for compilation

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

// Hash computation stub
inline bool cn_fast_hash(const void* data, size_t length, hash& result) {
    // Stub implementation - zero hash
    std::memset(result.data, 0, 32);
    return true;
}

// String to hash conversion
inline hash hash_from_string(const std::string& str) {
    hash result;
    if (str.length() == 64) {
        // Convert hex string to hash
        for (size_t i = 0; i < 32; ++i) {
            std::string byte_str = str.substr(i * 2, 2);
            result.data[i] = static_cast<uint8_t>(std::stoul(byte_str, nullptr, 16));
        }
    }
    return result;
}

// Hash to string conversion
inline std::string hash_to_string(const hash& h) {
    std::string result;
    result.reserve(64);
    const char hex_chars[] = "0123456789abcdef";
    for (size_t i = 0; i < 32; ++i) {
        result += hex_chars[(h.data[i] >> 4) & 0x0F];
        result += hex_chars[h.data[i] & 0x0F];
    }
    return result;
}

} // namespace crypto

namespace tools {

// SHA256 hash computation stub (void version for updater)
inline void sha256sum(const uint8_t* data, size_t size, crypto::hash& hash) {
    // Stub implementation - zero hash
    std::memset(hash.data, 0, 32);
}

} // namespace tools

namespace Tools {

// SHA256 hash computation stub
inline std::string sha256sum(const std::string& data) {
    crypto::hash h;
    crypto::cn_fast_hash(data.data(), data.size(), h);
    return crypto::hash_to_string(h);
}

// File hash computation stub
inline std::string sha256sum_file(const std::string& path) {
    // Stub implementation - return zero hash
    crypto::hash h;
    return crypto::hash_to_string(h);
}

// Default data directory stub
inline std::string getDefaultDataDirectory() {
    return "";
}

} // namespace Tools
