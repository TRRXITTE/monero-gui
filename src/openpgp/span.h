// Minimal span implementation for TRAAITT GUI compatibility
// This provides epee::span functionality required by openpgp code

#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>
#include <string>

namespace epee {

template<typename T>
class span {
public:
    using element_type = T;
    using value_type = typename std::remove_cv<T>::type;
    using size_type = std::size_t;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;

    constexpr span() noexcept : data_(nullptr), size_(0) {}

    constexpr span(pointer ptr, size_type count) noexcept
        : data_(ptr), size_(count) {}

    template<typename Container>
    constexpr span(Container& cont) noexcept
        : data_(cont.data()), size_(cont.size()) {}

    constexpr pointer data() const noexcept { return data_; }
    constexpr size_type size() const noexcept { return size_; }
    constexpr bool empty() const noexcept { return size_ == 0; }

    constexpr reference operator[](size_type idx) const { return data_[idx]; }
    constexpr pointer begin() const noexcept { return data_; }
    constexpr pointer end() const noexcept { return data_ + size_; }

private:
    pointer data_;
    size_type size_;
};

// Helper functions
template<typename T>
inline span<const uint8_t> to_byte_span(const span<T>& s) {
    return span<const uint8_t>(
        reinterpret_cast<const uint8_t*>(s.data()),
        s.size() * sizeof(T)
    );
}

template<typename T>
inline span<T> to_span(std::vector<T>& vec) {
    return span<T>(vec.data(), vec.size());
}

template<typename T>
inline span<const T> to_span(const std::vector<T>& vec) {
    return span<const T>(vec.data(), vec.size());
}

inline span<const char> to_span(const std::string& str) {
    return span<const char>(str.data(), str.size());
}

} // namespace epee
