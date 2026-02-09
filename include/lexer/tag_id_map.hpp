#pragma once

#include "token_traits.hpp"
#include "category_id.hpp"

namespace lexer {

// ------------------------------------------------------------
// CategoryTag
// ------------------------------------------------------------

template<class C>
constexpr auto categoryIdOf() -> CategoryID;

template<>
constexpr auto categoryIdOf<KeywordTag>() -> CategoryID {
    return CategoryID::Keyword;
}

template<>
constexpr auto categoryIdOf<OperatorTag>() -> CategoryID {
    return CategoryID::Operator;
}

template<>
constexpr auto categoryIdOf<LiteralTag>() -> CategoryID {
    return CategoryID::Literal;
}

template<>
constexpr auto categoryIdOf<SymbolTag>() -> CategoryID {
    return CategoryID::Symbol;
}

template<>
constexpr auto categoryIdOf<IdentifierTag>() -> CategoryID {
    return CategoryID::Identifier;
}

template<>
constexpr auto categoryIdOf<EndTag>() -> CategoryID {
    return CategoryID::End;
}

// 演算子カテゴリタグ
template<>
constexpr auto categoryIdOf<UnaryOperatorTag>() -> CategoryID {
    return CategoryID::Operator;
}

template<>
constexpr auto categoryIdOf<BinaryOperatorTag>() -> CategoryID {
    return CategoryID::Operator;
}

// ------------------------------------------------------------
// AssosiativeTag 結合性
// ------------------------------------------------------------

template<class A>
constexpr auto assocIdOf() -> AssocID;

template<>
constexpr auto assocIdOf<LeftAssociativeTag>() -> AssocID {
    return AssocID::Left;
}

template<>
constexpr auto assocIdOf<RightAssociativeTag>() -> AssocID {
    return AssocID::Right;
}

template<>
constexpr auto assocIdOf<NoAssociativeTag>() -> AssocID {
    return AssocID::None;
}

} // namespace lexer
