#pragma once

#include <cstddef>

namespace lexer {

template<class SourceTag>
class Position {
public:
    using TagType = SourceTag;

    constexpr Position() = default;
    constexpr Position(
        std::size_t pos,
        std::size_t line,
        std::size_t column,
        std::size_t end
    )   : pos_      {pos},
          line_     {line},
          column_   {column},
          end_      {end}
    {}

    // 行を進める
    // n文字進める
    // +=,-=演算子オーバロード

private:
    std::size_t pos_    = 0;     // 入力全体でのオフセット
    std::size_t line_   = 1;     // 行番号
    std::size_t column_ = 1;     // 列番号
    std::size_t end_    = 0;     // 入力終了
};
// 比較演算子
// +,-演算子オーバーロード



    
} // namespace lexer
