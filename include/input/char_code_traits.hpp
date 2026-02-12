/**
 * @file char_code_traits.hpp
 * @brief 文字コードの型特性
 * Tag → CharCodeTraits<Tag> → { EncoderType, DecoderType, CheckerType }
 * ↓
 * concept がその型のインターフェースを保証
 * ↓
 * Lexer / Parser が安全に使える
 */
#pragma once

#include <concepts>
#include <cstdint>
#include <string>
#include <type_traits>

namespace input::char_code {

// Tags.
struct UTF8Tag {};
struct UTF16Tag{};
struct UTF32Tag{};
struct ASCIITag {};

// OperationTags.
struct EncodeTag {};
struct DecodeTag {};
struct CheckTag  {};



// Concepts.
template<class E, class String>
concept Encodable =
std::invocable<E, char32_t> &&                  // Stateless
requires(E e, char32_t cp) {
    { e(cp) } -> std::same_as<String>;
};

template<class D>
concept Decordable = requires(D d) {
    { d.next() }        -> std::same_as<char32_t>;              // 1codepoint読み進める
    { d.peek() }        -> std::same_as<char32_t>;              // 先読み (状態を変えない)
    { d.hasNext() }     -> std::same_as<bool>;                  // まだ読み取れるか？
    { d.hasError() }    -> std::same_as<bool>;                  // Error状態
    { d.line() }        -> std::convertible_to<std::size_t>;    // 位置情報 (Lexerが使う)
    { d.column() }      -> std::convertible_to<std::size_t>;    // 位置情報 (Lexerが使う)
    { d.byteOffset() }  -> std::convertible_to<std::size_t>;    // 位置情報 (Lexerが使う)
};

template<class C, class String>
concept Checkable =
std::invocable<C, const String&> &&        // Stateless
requires(C c, const String& s) {
    { c(s) }  -> std::same_as<bool>;
};

// Forward declarations. (宣言のみ。定義はchar_code_traits.cppで特殊化する)
template<class Tag> class Encoder;

template<>
class Encoder<UTF8Tag> {
public:
    using StringType = std::u8string;
    auto operator()(char32_t cp) const -> bool;
};
template<>
class Encoder<UTF16Tag> {
public:
    using StringType = std::u16string;
    auto operator()(char32_t cp) const -> bool;
};
template<>
class Encoder<UTF32Tag> {
public:
    using StringType = std::u32string;
    auto operator()(char32_t cp) const -> bool;
};
template<>
class Encoder<ASCIITag> {
public:
    using StringType = std::string;
    auto operator()(char32_t cp) const -> bool;
};

// Forward declarations. (宣言のみ。定義はchar_code_traits.cppで特殊化する)
template<class Tag> class Decoder {};

template<>
class Decoder<UTF8Tag> {
public:
    using StringType = std::u8string;

    explicit Decoder(const StringType& input) noexcept;

    [[nodiscard]] auto hasNext()    const noexcept -> bool;
    [[nodiscard]] auto next()             noexcept -> char32_t;
    [[nodiscard]] auto peek()       const noexcept -> char32_t;
    [[nodiscard]] auto hasError()   const noexcept -> bool;
    [[nodiscard]] auto line()       const noexcept -> std::size_t;
    [[nodiscard]] auto column()     const noexcept -> std::size_t;
    [[nodiscard]] auto byteOffset() const noexcept -> std::size_t;

private:
    const StringType* input_;
    std::size_t pos_;
    std::size_t line_;
    std::size_t column_;
    bool hasError_;

    auto decodeOne(std::size_t& tempPos) const noexcept -> char32_t;
};


template<>
class Decoder<UTF16Tag> {
public:
    using StringType = std::u16string;

    explicit Decoder(const StringType& input) noexcept;

    [[nodiscard]] auto hasNext()    const noexcept -> bool       ;
    [[nodiscard]] auto next()             noexcept -> char32_t   ;
    [[nodiscard]] auto peek()       const noexcept -> char32_t   ;
    [[nodiscard]] auto hasError()   const noexcept -> bool       ;
    [[nodiscard]] auto line()       const noexcept -> std::size_t;
    [[nodiscard]] auto column()     const noexcept -> std::size_t;
    [[nodiscard]] auto byteOffset() const noexcept -> std::size_t;

private:
    const StringType* input_;
    std::size_t pos_;
    std::size_t line_;
    std::size_t column_;
    bool hasError_;

    auto decodeOne(std::size_t& tempPos) const noexcept -> char32_t;
};

template<>
class Decoder<UTF32Tag> {
public:
    using StringType = std::u32string;

    explicit Decoder(const StringType& input) noexcept;

    [[nodiscard]] auto hasNext()    const noexcept -> bool       ;
    [[nodiscard]] auto next()             noexcept -> char32_t   ;
    [[nodiscard]] auto peek()       const noexcept -> char32_t   ;
    [[nodiscard]] auto hasError()   const noexcept -> bool       ;
    [[nodiscard]] auto line()       const noexcept -> std::size_t;
    [[nodiscard]] auto column()     const noexcept -> std::size_t;
    [[nodiscard]] auto byteOffset() const noexcept -> std::size_t;

private:
    const StringType* input_;
    std::size_t pos_;
    std::size_t line_;
    std::size_t column_;
    bool hasError_;

    auto decodeOne(std::size_t& tempPos) const noexcept -> char32_t;
};

template<>
class Decoder<ASCIITag> {
public:
    using StringType = std::string;

    explicit Decoder(const StringType& input) noexcept;

    [[nodiscard]] auto hasNext()    const  noexcept -> bool       ;
    [[nodiscard]] auto next()              noexcept -> char32_t   ;
    [[nodiscard]] auto peek()       const  noexcept -> char32_t   ;
    [[nodiscard]] auto hasError()   const  noexcept -> bool       ;
    [[nodiscard]] auto line()       const  noexcept -> std::size_t;
    [[nodiscard]] auto column()     const  noexcept -> std::size_t;
    [[nodiscard]] auto byteOffset() const  noexcept -> std::size_t;

private:
    const StringType* input_;
    std::size_t pos_;
    std::size_t line_;
    std::size_t column_;
    bool hasError_;

    auto decodeOne(std::size_t& tempPos) const noexcept -> char32_t;
};


// Forward declarations. (宣言のみ。定義はchar_code_traits.cppで特殊化する)
template<class Tag> class Checker;

template<>
class Checker<UTF8Tag> {
public:
    using StringType = std::u8string;
    explicit Checker() = default;
    auto operator()(const StringType& s) const -> bool;
};
template<>
class Checker<UTF16Tag> {
public:
    using StringType = std::u16string;
    explicit Checker() = default;
    auto operator()(const StringType& s) const -> bool;
};
template<>
class Checker<UTF32Tag> {
public:
    using StringType = std::u32string;
    explicit Checker() = default;
    auto operator()(const StringType& s) const -> bool;
};
template<>
class Checker<ASCIITag> {
public:
    using StringType = std::string;
    explicit Checker() = default;
    auto operator()(const StringType& s) const -> bool;
};


// Traits (宣言のみ。Tag ごとに完全特殊化する)
template<class Tag>
struct CharCodeTraits;

// UTF-8 specialization.
template<>
struct CharCodeTraits<UTF8Tag> {
    using StringType  = std::u8string;
    using EncoderType = Encoder<UTF8Tag>;
    using DecoderType = Decoder<UTF8Tag>;
    using CheckerType = Checker<UTF8Tag>;
};

// UTF-16 specialization.
template<>
struct CharCodeTraits<UTF16Tag> {
    using StringType  = std::u16string;
    using EncoderType = Encoder<UTF16Tag>;
    using DecoderType = Decoder<UTF16Tag>;
    using CheckerType = Checker<UTF16Tag>;
};

// UTF-32 specialization.
template<>
struct CharCodeTraits<UTF32Tag> {
    using StringType  = std::u32string;
    using EncoderType = Encoder<UTF32Tag>;
    using DecoderType = Decoder<UTF32Tag>;
    using CheckerType = Checker<UTF32Tag>;
};

// ASCII specialization.
template<>
struct CharCodeTraits<ASCIITag> {
    using StringType  = std::string;    // 1バイト固定
    using EncoderType = Encoder<ASCIITag>;
    using DecoderType = Decoder<ASCIITag>;
    using CheckerType = Checker<ASCIITag>;
};

} // namespace input::char_code
