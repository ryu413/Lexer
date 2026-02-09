/**
 * @file token_traits.hpp
 * @brief TokenKindの型特性 「型で表現する性質」
 * @details
 *      - カテゴリタグ
 *      - 演算子種別タグ
 *      - 結合性タグ
 *      - 分類ロジック TagOf, OperatorKind concept
 * 
 */
#pragma once

#include <type_traits>
#include <concepts>

namespace lexer {

// ------------------------------------------------------------
// 前方宣言
// ------------------------------------------------------------

template<class CategoryTag, class AssocTag, class ExtTag>
class TokenKind;

// ------------------------------------------------------------
// カテゴリタグ
// ------------------------------------------------------------

struct KeywordTag    {};
struct OperatorTag   {};
struct LiteralTag    {};
struct SymbolTag     {};
struct IdentifierTag {};
struct EndTag        {};

// 演算子カテゴリタグ
struct UnaryOperatorTag  : OperatorTag {};
struct BinaryOperatorTag : OperatorTag {};

// ------------------------------------------------------------
// 結合性タグ
// ------------------------------------------------------------

struct LeftAssociativeTag {};
struct RightAssociativeTag {};
struct NoAssociativeTag {};

// ------------------------------------------------------------
// TagOf : TokenKind から CategoryTag を抽出
// ------------------------------------------------------------

template<class T>
struct TagOf {
    using Type = void;  // defaultはvoid (非 TokenKind)
};

// TokenKind用 specialization
template<class CategoryTag, class AssocTag, class ExtTag>
struct TagOf<TokenKind<CategoryTag, AssocTag, ExtTag>> {
    using Type = CategoryTag;
};

// ------------------------------------------------------------
// OperatorKind concept
// ------------------------------------------------------------

// デフォルトは false
template<class T>
struct IsOperatorCategoryTag : std::false_type {};

// OperatorTagとその派生は true
template<>
struct IsOperatorCategoryTag<OperatorTag> : std::true_type {};

template<>
struct IsOperatorCategoryTag<UnaryOperatorTag> : std::true_type {};

template<>
struct IsOperatorCategoryTag<BinaryOperatorTag> : std::true_type {};

template<class T>
constexpr bool isOperatorKind_v =
    IsOperatorCategoryTag<typename TagOf<T>::Type>::value;

/// @brief concept
template<class T>
concept OperatorKind = isOperatorKind_v<T>;

}   // namespace lexer