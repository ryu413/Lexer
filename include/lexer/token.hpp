#pragma once

#include <string_view>
#include "token_kind_base.hpp"

namespace lexer {

class Token {
public:
    using Base = TokenKindBase;

    Token(
        const Base& kind,
        std::string_view lexeme,
        std::size_t pos,
        std::size_t line,
        std::size_t column
    )
        : kind_     {&kind},
          lexeme_   {lexeme},
          pos_      {pos},
          line_     {line},
          column_   {column}
    {}

    // Accessor.
    auto kind()   const noexcept -> const Base& { return *kind_; }
    auto lexeme() const noexcept -> std::string_view { return lexeme_; }
    auto pos()    const noexcept -> std::size_t { return pos_; }
    auto line()   const noexcept -> std::size_t { return line_; }
    auto column() const noexcept -> std::size_t { return column_; }

    // tokenkind.member
    auto category() const noexcept -> CategoryID {
        return kind_ -> category();
    }
    auto associativity() const noexcept -> AssocID {
        return kind_ -> associativity();
    }
    auto precedence() const noexcept -> int {
        return kind_ -> precedence();
    }

private:
    const Base*         kind_;          // 型消去された種別
    std::string_view    lexeme_;        // 入力バッファの一部を参照
    std::size_t         pos_;           // バイト位置
    std::size_t         line_;          // 行番号
    std::size_t         column_;        // 列番号
};
    
} // namespace lexer
