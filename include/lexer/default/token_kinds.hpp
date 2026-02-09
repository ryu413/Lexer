/**
 * @file token_kinds.hpp
 * @brief 標準トークンセット（キーワード・演算子・記号など）
 * 
 */
#pragma once

#include "../token_kind.hpp"
#include "../token_traits.hpp"

namespace lexer::default_tokens {
    
// -----------------------------
// キーワード
// -----------------------------
inline const TokenKind<KeywordTag> If      {"If",      true};
inline const TokenKind<KeywordTag> Else    {"Else",    true};
inline const TokenKind<KeywordTag> While   {"While",   true};
inline const TokenKind<KeywordTag> Return  {"Return",  true};

// -----------------------------
// リテラル
// -----------------------------
inline const TokenKind<LiteralTag> Number  {"Number",  true};
inline const TokenKind<LiteralTag> String  {"String",  true};

// -----------------------------
// 記号
// -----------------------------
inline const TokenKind<SymbolTag> LParen   {"(", true};
inline const TokenKind<SymbolTag> RParen   {")", true};
inline const TokenKind<SymbolTag> LBrace   {"{", true};
inline const TokenKind<SymbolTag> RBrace   {"}", true};
inline const TokenKind<SymbolTag> Comma    {",", true};
inline const TokenKind<SymbolTag> Semicolon{";", true};

// -----------------------------
// 演算子（単項・二項）
// -----------------------------
inline const TokenKind<UnaryOperatorTag, RightAssociativeTag> Neg {
    "Neg", true, 30
};

inline const TokenKind<BinaryOperatorTag, LeftAssociativeTag> Add {
    "Add", true, 10
};

inline const TokenKind<BinaryOperatorTag, LeftAssociativeTag> Sub {
    "Sub", true, 10
};

inline const TokenKind<BinaryOperatorTag, LeftAssociativeTag> Mul {
    "Mul", true, 20
};

inline const TokenKind<BinaryOperatorTag, LeftAssociativeTag> Div {
    "Div", true, 20
};

// -----------------------------
// End
// -----------------------------
inline const TokenKind<EndTag> End {"<end>", true};



} // namespace lexer::default_tokens
