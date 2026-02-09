/**
 * @file symbol_storage.hpp
 * @brief TokenKindBase を keyに紐づけて保持する辞書
 * 字句解析用シンボルテーブル
 * @note 意味解析用のシンボルテーブルはパーサでは必要になる
 */
#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <memory>
#include <optional>

#include "token_kind_base.hpp"
#include "token_kind_holder.hpp"

namespace lexer {

class SymbolStorage {
public:
    using Base = TokenKindBase;
    
    // --------------------------------------------------------
    // 登録
    // --------------------------------------------------------

    // 静的記号の登録
    auto defineStatic(const std::string& key, const Base& kind) -> void;
    
    // 動的記号の登録
    auto defineDynamic(const std::string& key, const Base& kind) -> void;

    // 動的記号のクリア
    auto clearDynamic() -> void;
    
    // --------------------------------------------------------
    // 取得 lookup (Tokenizer が使う)
    // --------------------------------------------------------
    
    auto lookupStatic(const std::string& key) const -> const Base*;
    auto lookupDynamic(const std::string& key) const -> const Base*;

    // --------------------------------------------------------
    // キー一覧 (SymbolIndex が使う)
    // --------------------------------------------------------

    auto staticKeys() const -> std::vector<std::string>;
    auto dynamicKeys() const -> std::vector<std::string>;
    
private:
    // 型消去された TokenKindを保持する
    using Storage = std::unordered_map<std::string, std::unique_ptr<Base>>;

    Storage staticSymbols_;     // static : 言語仕様の固定記号
    Storage dynamicSymbols_;    // dynamic: ユーザ定義記号
};
    
} // namespace lexer
