// TRAAITT Compatibility Stub for epee/string_tools.h
// Minimal string utilities for compilation

#pragma once

#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace epee {
namespace string_tools {

// Hex conversion utilities
inline std::string pod_to_hex(const void* data, size_t size) {
    std::ostringstream oss;
    const unsigned char* bytes = static_cast<const unsigned char*>(data);
    for (size_t i = 0; i < size; ++i) {
        oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(bytes[i]);
    }
    return oss.str();
}

template<typename T>
std::string pod_to_hex(const T& val) {
    return pod_to_hex(&val, sizeof(T));
}

inline bool hex_to_pod(const std::string& hex, void* data, size_t size) {
    if (hex.length() != size * 2) return false;
    unsigned char* bytes = static_cast<unsigned char*>(data);
    for (size_t i = 0; i < size; ++i) {
        std::string byte_str = hex.substr(i * 2, 2);
        bytes[i] = static_cast<unsigned char>(std::stoul(byte_str, nullptr, 16));
    }
    return true;
}

template<typename T>
bool hex_to_pod(const std::string& hex, T& val) {
    return hex_to_pod(hex, &val, sizeof(T));
}

// String trimming
inline std::string& trim_left(std::string& str) {
    str.erase(str.begin(), std::find_if(str.begin(), str.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
    return str;
}

inline std::string& trim_right(std::string& str) {
    str.erase(std::find_if(str.rbegin(), str.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), str.end());
    return str;
}

inline std::string& trim(std::string& str) {
    return trim_left(trim_right(str));
}

// String splitting
inline std::vector<std::string> split(const std::string& str, const std::string& delimiters = " \t\n\r") {
    std::vector<std::string> result;
    size_t start = 0;
    size_t end = str.find_first_of(delimiters);

    while (end != std::string::npos) {
        if (end != start) {
            result.push_back(str.substr(start, end - start));
        }
        start = end + 1;
        end = str.find_first_of(delimiters, start);
    }

    if (start < str.length()) {
        result.push_back(str.substr(start));
    }

    return result;
}

// String conversion
template<typename T>
bool get_xtype_from_string(T& val, const std::string& str) {
    std::istringstream iss(str);
    return !!(iss >> val);
}

inline bool parse_peer_from_string(uint32_t& ip, uint16_t& port, const std::string& addr) {
    // Stub implementation
    return false;
}

// Buffer to hex string
inline std::string buff_to_hex_nodelimer(const std::string& src) {
    return pod_to_hex(src.data(), src.size());
}

} // namespace string_tools
} // namespace epee
