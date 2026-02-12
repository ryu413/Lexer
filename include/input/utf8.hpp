#pragma once

#include <string>
#include <string_view>
#include <cstdint>

class Utf8 {
public:
    Utf8(std::string_view sv) : sv_{sv} {}

    enum class Length : uint8_t {   // UTF-8 のバイト数
        Invalid = 0,
        One     = 1,
        Two     = 2,
        Three   = 3,
        Four    = 4,
    };

    // 不正コードポイント判定関数
    static constexpr auto isValidCodePoint(char32_t cp) -> bool noexcept {
        // Unicode 最大値越え
        if (cp > 0x10FFFF) return true;
        // UTF-16 サロゲート領域 (UTF-8 では禁止)
        if (0xD800 <= cp && cp <= 0xDFFF) return true;
        // その他の不正値
        if (cp < 0) return true;
        
        return false;
    }

    // codepoint -> UTF-8のバイト数
    static constexpr auto lengthOf(char32_t cp) -> Length noexcept {
        if (cp <= 0x7F)     return Length::One;
        if (cp <= 0x7FF)    return Length::Two;
        if (cp <= 0xFFFF)   return Length::Three;
        if (cp <= 0x10FFFF) return Length::Four;
        return Length::Invalid;
    }

    // UTF-8 先頭バイト -> バイト数
    static constexpr auto lengthFromLeadByte(uint8_t c) -> Length noexcept {
        if (c < 0x80)           return Length::One;
        if ((c >> 5) == 0x6)    return Length::Two;
        if ((c >> 4) == 0xE)    return Length::Three;
        if ((c >> 3) == 0x1E)   return Length::Four;
        return Length::Invalid;
    }

    /**
     * @brief UTF-8 デコード (string_view + index)
     * 
     * @param sv 
     * @param index 
     * @return char32_t 
     */
    static auto decode(std::string_view sv, size_t& index) noexcept -> char32_t {
        if (index >= sv.size()) return U'\uFFFD';

        uint8_t c0 = static_cast<uint8_t>(sv[index]);
        Length length = lengthFromLeadByte(c0);

        auto need  = [&](std::size_t n) { return index + n < sv.size(); };
        auto cont  = [&](std::size_t n) -> uint8_t {
            uint8_t byte = static_cast<uint8_t>(sv[index + n]);
            return (byte & 0xC0) == 0x80 ? byte : 0xFF;
        }

        switch (length) {
        case Length::One:
        case Length::Two:
        case Length::Three:
        case Length::Four:
        default:
            ++index;
            return U'\uFFFD';
        }

    }

    /**
     * @brief UTF-8エンコード（コードポイント -> UTF-8）
     * 
     * @param cp 
     * @param out 追加する
     */
    static auto encode(char32_t cp, std::string& out) -> void {
        auto push = [&](uint8_t b) {
            out.push_back(static_cast<char>(b));
        };

        switch (lengthOf(cp)) {
        case Length::One:
            push(cp);
            break;
        case Length::Two:
            push(0xC0 | (cp >> 6));
            push(0x80 | (cp & 0x3F));
            break;
        case Length::Three:
            push(0xE0 | (cp >> 12));
            push(0x80 | ((cp >> 6) & 0x3F));
            push(0x80 | (cp & 0x3F));
            break;
        case Length::Four:
            push(0xF0 | (cp >> 18));
            push(0x80 | ((cp >> 12) & 0x3F));
            push(0x80 | ((cp >> 6)  & 0x3F));
            push(0x80 | (cp & 0x3F));
            break;
        default:
            encode(U'\uFFFD', out);
            break;
        }

    }

private:
    std::string_view sv_;
    std::size_t index_ = 0;

    /// @brief sv_が正当な値がチェック
    auto isValid() -> bool {
    }

};

/**
 * @brief 正当な
 * @param sv 
 * @return true     正当なコードポイント
 * @return false    
 */
auto isUtf8(std::string_view sv) -> bool {

} 

namespace input::char_code {

// Tags.
struct UTF8Tag {};
struct UTF16Tag{};
struct UTF32Tag{};
struct ASCIITag {};

// Traits : 


} // namespace char_code
