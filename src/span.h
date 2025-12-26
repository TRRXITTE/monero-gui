// TRAAITT Compatibility Stub for span.h
// Minimal span implementation for compilation

#pragma once

#include <cstddef>
#include <iterator>
#include <vector>
#include <string>

namespace epee {

template<typename T>
class span {
public:
    using element_type = T;
    using value_type = typename std::remove_cv<T>::type;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using iterator = pointer;
    using const_iterator = const_pointer;

    constexpr span() noexcept : data_(nullptr), size_(0) {}
    constexpr span(pointer ptr, size_type count) noexcept : data_(ptr), size_(count) {}

    template<std::size_t N>
    constexpr span(element_type (&arr)[N]) noexcept : data_(arr), size_(N) {}

    constexpr iterator begin() const noexcept { return data_; }
    constexpr iterator end() const noexcept { return data_ + size_; }
    constexpr const_iterator cbegin() const noexcept { return data_; }
    constexpr const_iterator cend() const noexcept { return data_ + size_; }

    constexpr reference operator[](size_type idx) const { return data_[idx]; }
    constexpr pointer data() const noexcept { return data_; }
    constexpr size_type size() const noexcept { return size_; }
    constexpr bool empty() const noexcept { return size_ == 0; }

private:
    pointer data_;
    size_type size_;
};

// Utility function to create span from vector
template<typename T>
span<const T> to_span(const std::vector<T>& vec) {
    return span<const T>(vec.data(), vec.size());
}

template<typename T>
span<T> to_span(std::vector<T>& vec) {
    return span<T>(vec.data(), vec.size());
}

// Overload for string
inline span<const char> to_span(const std::string& str) {
    return span<const char>(str.data(), str.size());
}

} // namespace epee
