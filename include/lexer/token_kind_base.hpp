/**
 * @file token_kind_base.hpp
 * @brief 型消去 (type erasure)のため共通基底クラス
 * 
 * 
 */
#pragma once

#include <memory>
#include <string>

#include "category_id.hpp"
#include "token_traits.hpp"

namespace lexer {

class TokenKindBase {
public:
    virtual ~TokenKindBase() = default;

    // 型消去のための複製
    virtual auto clone() const -> std::unique_ptr<TokenKindBase> = 0;

    // TokenKind が持つ性質
    virtual auto name() const -> const std::string& = 0;
    virtual auto isStatic() const -> bool = 0;
    virtual auto precedence() const -> int = 0;

    // CategoryTag/AssociativityTag を ID に変換して返す
    virtual auto associativity() const noexcept -> AssocID = 0;
    virtual auto category() const noexcept -> CategoryID = 0;

    // 拡張タグ (必要なら ID 化可能)
    virtual auto extensionalId() const noexcept -> ExtID = 0;

    // 型安全なアクセスは「呼び出し側が Holder の型を知っている前提」で行う
};


} // namespace lexer
