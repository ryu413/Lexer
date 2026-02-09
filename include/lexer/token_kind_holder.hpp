/**
 * @file token_kind_holder.hpp
 * @brief 型消去 (type erasure)
 * @details CRTP + staticID
 * 
 */

#pragma once

#include "token_kind.hpp"
#include "token_kind_base.hpp"
#include "token_traits.hpp"
#include "category_id.hpp"

namespace lexer {

template<class C, class A, class E>
class TokenKindHolder : public TokenKindBase {
public:
    using Kind = TokenKind<C,A,E>;
    using Self = TokenKindHolder<C,A,E>;

    explicit TokenKindHolder(Kind kind)
        : kind_{std::move(kind)} {}

    // clone() : SymbolStorageで使う
    auto clone() const -> std::unique_ptr<TokenKindBase> override {
        return std::make_unique<Self>(*this);
    }

    // 値で表現する性質
    auto name() const -> const std::string& override {
        return kind_.name();
    }

    auto isStatic() const -> bool override {
        return kind_.isStatic();
    }

    auto precedence() const -> int override {
        return kind_.precedence();
    }

    // 型で表現する性質 (TokenTraitsを使う)
    auto category() const noexcept -> CategoryID override {
        return categoryIdOf<C>();
    }

    auto associativity() const noexcept -> AssocID override {
        return assocIdOf<A>();
    }

    auto extensionalId() const -> int override {
        return extIdOf<E>();
    }

    // Accessor.
    auto tokenKind() const noexcept -> const Kind& {
        return kind_;
    }

private:
    // TokenKindは値オブジェクト、TokenKindBaseの不変(immutable)であるべき -> const
    const Kind kind_;
};

} // namespace lexer
