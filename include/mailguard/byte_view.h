// byte_view.h - MailGuard MIME Core
// A safe, non-owning view of a contiguous sequence of bytes.

#ifndef MAILGUARD_BYTE_VIEW_H
#define MAILGUARD_BYTE_VIEW_H

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace mailguard {

class byte_view {
public:
    constexpr byte_view() noexcept : data_(nullptr), size_(0) {}

    constexpr byte_view(const uint8_t* data, size_t size) noexcept
        : data_(data), size_(size) {}

    template <size_t N>
    constexpr byte_view(const char (&literal)[N]) noexcept
        : data_(reinterpret_cast<const uint8_t*>(literal)), size_(N - 1) {}

    explicit constexpr byte_view(std::string_view sv) noexcept
        : data_(reinterpret_cast<const uint8_t*>(sv.data())), size_(sv.size()) {}

    constexpr const uint8_t* data() const noexcept { return data_; }
    constexpr size_t size() const noexcept { return size_; }
    constexpr bool empty() const noexcept { return size_ == 0; }

    uint8_t operator[](size_t index) const {
        if (index >= size_)
            throw std::out_of_range("byte_view: index out of bounds");
        return data_[index];
    }

    byte_view subview(size_t offset, size_t count) const {
        if (offset + count > size_)
            throw std::out_of_range("byte_view::subview: offset + count exceeds size");
        return byte_view(data_ + offset, count);
    }

    uint8_t front() const { return (*this)[0]; }
    uint8_t back() const { return (*this)[size_ - 1]; }

    bool operator==(const byte_view& other) const noexcept {
        if (size_ != other.size_) return false;
        if (data_ == other.data_) return true;
        for (size_t i = 0; i < size_; ++i)
            if (data_[i] != other.data_[i]) return false;
        return true;
    }

    bool operator!=(const byte_view& other) const noexcept {
        return !(*this == other);
    }

    const uint8_t* begin() const noexcept { return data_; }
    const uint8_t* end() const noexcept { return data_ + size_; }

private:
    const uint8_t* data_;
    size_t size_;
};

} // namespace mailguard

#endif // MAILGUARD_BYTE_VIEW_H