#include "input/char_code_traits.hpp"

namespace input::char_code {

// ============================================================
// Encoder 空実装
// ============================================================

auto Encoder<UTF8Tag>::operator()(char32_t) const -> StringType {
    return {};
}

auto Encoder<UTF16Tag>::operator()(char32_t) const -> StringType {
    return {};
}

auto Encoder<UTF32Tag>::operator()(char32_t) const -> StringType {
    return {};
}

auto Encoder<ASCIITag>::operator()(char32_t) const -> StringType {
    return {};
}

// ============================================================
// Decoder<UTF8Tag>
// ============================================================

Decoder<UTF8Tag>::Decoder(const StringType& input) noexcept
    : input_(&input), pos_(0), line_(1), column_(1), hasError_(false) {}

auto Decoder<UTF8Tag>::hasNext() const -> bool noexcept { return false; }
auto Decoder<UTF8Tag>::next() -> char32_t noexcept { return U'\0'; }
auto Decoder<UTF8Tag>::peek() const -> char32_t noexcept { return U'\0'; }
auto Decoder<UTF8Tag>::hasError() const -> bool noexcept { return hasError_; }
auto Decoder<UTF8Tag>::line() const -> std::size_t noexcept { return line_; }
auto Decoder<UTF8Tag>::column() const -> std::size_t noexcept { return column_; }
auto Decoder<UTF8Tag>::byteOffset() const -> std::size_t noexcept { return pos_; }

auto Decoder<UTF8Tag>::decodeOne(std::size_t&) const -> char32_t noexcept {
    return U'\0';
}

// ============================================================
// Decoder<UTF16Tag>
// ============================================================

Decoder<UTF16Tag>::Decoder(const StringType& input) noexcept
    : input_(&input), pos_(0), line_(1), column_(1), hasError_(false) {}

auto Decoder<UTF16Tag>::hasNext() const -> bool noexcept { return false; }
auto Decoder<UTF16Tag>::next() -> char32_t noexcept { return U'\0'; }
auto Decoder<UTF16Tag>::peek() const -> char32_t noexcept { return U'\0'; }
auto Decoder<UTF16Tag>::hasError() const -> bool noexcept { return hasError_; }
auto Decoder<UTF16Tag>::line() const -> std::size_t noexcept { return line_; }
auto Decoder<UTF16Tag>::column() const -> std::size_t noexcept { return column_; }
auto Decoder<UTF16Tag>::byteOffset() const -> std::size_t noexcept { return pos_; }

auto Decoder<UTF16Tag>::decodeOne(std::size_t&) const -> char32_t noexcept {
    return U'\0';
}

// ============================================================
// Decoder<UTF32Tag>
// ============================================================

Decoder<UTF32Tag>::Decoder(const StringType& input) noexcept
    : input_(&input), pos_(0), line_(1), column_(1), hasError_(false) {}

auto Decoder<UTF32Tag>::hasNext() const -> bool noexcept { return false; }
auto Decoder<UTF32Tag>::next() -> char32_t noexcept { return U'\0'; }
auto Decoder<UTF32Tag>::peek() const -> char32_t noexcept { return U'\0'; }
auto Decoder<UTF32Tag>::hasError() const -> bool noexcept { return hasError_; }
auto Decoder<UTF32Tag>::line() const -> std::size_t noexcept { return line_; }
auto Decoder<UTF32Tag>::column() const -> std::size_t noexcept { return column_; }
auto Decoder<UTF32Tag>::byteOffset() const -> std::size_t noexcept { return pos_; }

auto Decoder<UTF32Tag>::decodeOne(std::size_t&) const -> char32_t noexcept {
    return U'\0';
}

// ============================================================
// Checker 空実装
// ============================================================

auto Checker<ASCIITag>::operator()(const StringType&) const -> bool {
    return true;
}

auto Checker<UTF16Tag>::operator()(const StringType&) const -> bool {
    return true;
}

auto Checker<UTF32Tag>::operator()(const StringType&) const -> bool {
    return true;
}

auto Checker<UTF8Tag>::operator()(const StringType&) const -> bool {
    return true;
}

} // namespace input::char_code