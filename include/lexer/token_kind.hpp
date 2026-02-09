/**
 * @file token_kind.hpp
 * @brief TokenKind -「値で表現する性質」を持つトークン種別
 */
#pragma once

#include <string>
#include "category_id.hpp"
#include "token_traits.hpp"
#include "extensional_tag.hpp"

namespace lexer {

/**
 * @brief TokenKind 
 * @tparam CategoryTag          カテゴリ (Keyword, Operator, Literal ...)
 * @tparam AssociativityTag     結合性 (Left, Right, None)
 * @tparam ExtensionalTag       拡張
 * @details
 *  - カテゴリと結合性は「型」で表現する性質（Token_traits.hpp）
 *  - precedence は「値」で表現する性質（TokenKind自身が持つ）
 */
template<
    class CategoryTag,
    class AssociativityTag = NoAssociativeTag,
    class ExtensionalTag   = NoExtensionalTag
>
class TokenKind {
public:
    using Category      = CategoryTag;
    using Associativity = AssociativityTag;
    using Extensional   = ExtensionalTag;

    // Constructor
    constexpr TokenKind(std::string name, bool isStatic, int precedence = 0)
        : name_{std::move(name)}, isStatic_{isStatic}, precedence_{precedence}
    {}

    // Accessor.
    auto name() const noexcept -> const std::string& {
        return name_;
    }
    auto isStatic() const noexcept -> bool {
        return isStatic_;
    }
    auto precedence() const noexcept -> int {
        return precedence_;
    }

private:
    std::string name_;               // 記号名（内部名）
    bool        isStatic_;           // 静的ロジックを用いるか？
    int         precedence_;         // 優先順位（値で表現する性質）
};

template<class C, class A, class E>
constexpr auto operator==(
    const TokenKind<C,A,E>& a,
    const TokenKind<C,A,E>& b
) noexcept -> bool {
    return a.name()       == b.name()
        && a.isStatic()   == b.isStatic()
        && a.precedence() == b.precedence();
}

template<class C, class A, class E>
constexpr auto operator!=(
    const TokenKind<C,A,E>& a,
    const TokenKind<C,A,E>& b
) noexcept -> bool {
    return !(a == b);
}

}   // namesapce lexer