/**
 * @file key_list.hpp
 * @brief KeyList: SymbolStorage からキーを収集し、長さ順にソートしたビュー
 */
#pragma once

#include <vector>
#include <string>

namespace lexer {

// ------------------------------------------------------------
// 前方宣言
// ------------------------------------------------------------

class SymbolStorage;

// ------------------------------------------------------------
// KeyList
// ------------------------------------------------------------

class KeyList {
public:
    // KeyListを構築する
    explicit KeyList(const SymbolStorage& storage);
    /**
     * @brief KeyList再構築用の関数
     * @param storage 
     */
    auto build(const SymbolStorage& storage) -> void;

    /// @brief Tokenizerが使うキーリスト
    auto keys() const -> const std::vector<std::string>&;

private:
    static auto sortByLength(std::vector<std::string>& keys) -> void;

    std::vector<std::string> keys_;
};

    
} // namespace lexer
