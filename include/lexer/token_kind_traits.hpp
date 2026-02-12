///@file token_kind_traits.hpp
///@brief TokenKindの型特性 「型で表現する性質」
#pragma once

#include <type_traits>
#include <concepts>

namespace lexer {

// ============================================================
// category
// ============================================================

namespace category {

// ID.
enum class ID {
    Keyword,
    Operator,
    Literal,
    Symbol,
    Identifier,
    End
};

// Tags.
struct KeywordTag    {};
struct OperatorTag   {};
struct LiteralTag    {};
struct SymbolTag     {};
struct IdentifierTag {};
struct EndTag        {};

struct UnaryOperatorTag  : OperatorTag {};
struct BinaryOperatorTag : OperatorTag {};

// Traits : Tag -> ID.
template<class C>
constexpr auto idOf() -> ID;

template<> constexpr auto idOf<KeywordTag>()        -> ID { return ID::Keyword; }
template<> constexpr auto idOf<OperatorTag>()       -> ID { return ID::Operator; }
template<> constexpr auto idOf<LiteralTag>()        -> ID { return ID::Literal; }
template<> constexpr auto idOf<SymbolTag>()         -> ID { return ID::Symbol; }
template<> constexpr auto idOf<IdentifierTag>()     -> ID { return ID::Identifier; }
template<> constexpr auto idOf<EndTag>()            -> ID { return ID::End; }
template<> constexpr auto idOf<UnaryOperatorTag>()  -> ID { return ID::Operator; }
template<> constexpr auto idOf<BinaryOperatorTag>() -> ID { return ID::Operator; }

// OperatorKind 判定用 (default false_type派生) 
template<class T>
struct IsOperatorTag : std::false_type {};

template<> struct IsOperatorTag<OperatorTag>        : std::true_type {};
template<> struct IsOperatorTag<UnaryOperatorTag>   : std::true_type {};
template<> struct IsOperatorTag<BinaryOperatorTag>  : std::true_type {};

} // namespace category

// ============================================================
// associativity
// ============================================================

namespace associativity {

// ID.
enum class ID {
    Left,
    Right,
    None
};

// Tags.
struct LeftAssociativeTag {};
struct RightAssociativeTag {};
struct NoAssociativeTag {};

// Traits : Tag -> ID.
template<class A>
constexpr auto idOf() -> ID;

template<> constexpr auto idOf<LeftAssociativeTag>()    -> ID { return ID::Left; }
template<> constexpr auto idOf<RightAssociativeTag>()   -> ID { return ID::Right; }
template<> constexpr auto idOf<NoAssociativeTag>()      -> ID { return ID::None; }
    
} // namespace associativity

// ============================================================
// extensional
// ============================================================

namespace extensional {

// ID.
enum class ID {
    None = 0,
    // Example 1, ... ユーザが追加可能
};

// Tags.
struct NoExtensionalTag {};

// Traits : Tag -> ID.
template<class E>
constexpr auto idOf() -> ID {
    return ID::None;
}

template<> constexpr auto idOf<NoExtensionalTag>() -> ID { return ID::None; }
// 特殊化ユーザ定義可能

} // namespace extensional

// ============================================================
// 公開 API 用の ID エイリアス
// ============================================================

using CategoryID        = category::ID;
using AssociativityID   = associativity::ID;
using ExtensionalID     = extensional::ID;

// 公開 API : Tag -> ID の統一インターフェス
template<class C>
constexpr auto categoryIdOf() -> CategoryID {
    return category::idOf<C>();
} 
template<class A>
constexpr auto associativityIdOf() -> AssociativityID {
    return associativity::idOf<A>();
} 
template<class E>
constexpr auto extensionalIdOf() -> ExtensionalID {
    return extensional::idOf<E>();
}

// ============================================================
// TokenKind 関連 (型特性)
// ============================================================

// 前方宣言
template<class CategoryTag, class AssociativityTag, class ExtensionalTag>
class TokenKind;

namespace token::kind {
// 型パラメータ抽出
// CategoryTag 抽出
template<class T>
struct CategoryOf { using Type = void; };

template<class C, class A, class E>
struct CategoryOf<TokenKind<C,A,E>> {
    using Type = C;
};

// AssociativityTag 抽出
template<class T>
struct AssociativityOf { using Type = void; };

template<class C, class A, class E>
struct AssociativityOf<TokenKind<C,A,E>> {
    using Type = A;
};

// ExtensionalTag 抽出
template<class T>
struct ExtensionalOf { using Type = void; };

template<class C, class A, class E>
struct ExtensionalOf<TokenKind<C,A,E>> {
    using Type = E;
};

// 便利エイリアス
template<class T>
using CategoryTagOf      = typename CategoryOf<T>::Type;
template<class T>
using AssociativityTagOf = typename AssociativityOf<T>::Type;
template<class T>
using ExtensionalTagOf   = typename ExtensionalOf<T>::Type;

/// @brief TokenKindTraits 本体
template<class T>
struct TokenKindTraits {
    using CategoryTag       = CategoryTagOf<T>;
    using AssociativityTag  = AssociativityTagOf<T>;
    using ExtensionalTag    = ExtensionalTagOf<T>;
    
    static constexpr CategoryID      category_id = categoryIdOf<CategoryTag>();
    static constexpr AssociativityID assoc_id    = associativityIdOf<AssociativityTag>();
    static constexpr ExtensionalID   ext_id      = extensionalIdOf<ExtensionalTag>();
};

// OperatorKind concept (TokenKind に対して)
template<class T>
struct TagOf { using Type = void; };

template<class C, class A, class E>
struct TagOf<TokenKind<C,A,E>> {
    using Type = C;
};

template<class T>
constexpr bool IsOperatorKind_v =
    category::IsOperatorTag<typename TagOf<T>::Type>::value;

template<class T>
concept OperatorKind = IsOperatorKind_v<T>;


} // namespace token::kind

} // namespace lexer

