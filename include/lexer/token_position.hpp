#pragma once

#include <string>
#include <cstddef>

namespace lexer {

// 改行体系
enum class LineEndingID {
    LF,     // Line Feed        "\n"
    CR,     // Carriage Return  "\r"
    CRLF    // Carriage Return + Line Feed "\r\n"
};

enum class CharWidthID {
    HalfWidth,
    FullWidth,
};

template<class L>
constexpr auto lineEndingID() -> LineEndingID;

template<class C>
constexpr auto charWidthID() -> CharWidthID;

// ------------------------------------------------------------
// PositionTraits宣言
// ------------------------------------------------------------

template<class SourceTag>
class Position;

// ------------------------------------------------------------
// PositionTraits<FileTag>
// ------------------------------------------------------------
// ------------------------------------------------------------
// PositionTraits<MacroTag>
// ------------------------------------------------------------
// ------------------------------------------------------------
// PositionTraits<IncludeTag>
// ------------------------------------------------------------

// Traits
template<class Tag>
struct PositionTraits {
    static auto position(const Position<Tag>& p) -> std::size_t { return p.pos(); } 
    static auto line(const Position<Tag>& p) -> std::size_t { return p.line(); } 
    static auto column(const Position<Tag>& p) -> std::size_t { return p.column(); } 
    static auto end(const Position<Tag>& p) -> std::size_t { return p.end(); } 
    static auto fileName(const Position<Tag>& p) -> const std::string&  { return p.(); } 
    static auto floderName(const Position<Tag>& p) -> const std::string& { return p.(); } 
};

namespace pos {
template<class Tag>

auto position(const Position<Tag>& p) -> std::size_t {
    return PositionTraits<Tag>::position(p);
} 

template<class Tag>
auto line(const Position<Tag>& p) -> std::size_t {
    return PositionTraits<Tag>::line(p);
} 

template<class Tag>
auto column(const Position<Tag>& p) -> std::size_t {
    return PositionTraits<Tag>::column(p);
} 

template<class Tag>
auto end(const Position<Tag>& p) -> std::size_t {
    return PositionTraits<Tag>::end(p);
} 

template<class Tag>
auto fileName(const Position<Tag>& p) -> const std::string& {
    return PositionTraits<Tag>::fileName(p);
}

template<class Tag>
auto folderName(const Position<Tag>& p) -> const std::string& {
    return PositionTraits<Tag>::folderName(p);
}

} // namespace pos
    
} // namespace lexer
