#pragma once

namespace lexer {

enum class CategoryID {
    Keyword,
    Operator,
    Literal,
    Symbol,
    Identifier,
    End
};

enum class AssocID {
    Left,
    Right,
    None
};

}