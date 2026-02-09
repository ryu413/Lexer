#include "symbol_storage.hpp"

namespace lexer {

// --------------------------------------------------------
// 登録
// --------------------------------------------------------

// 静的記号の登録
auto SymbolStorage::defineStatic(const std::string& key, const Base& kind) -> void {
    staticSymbols_[key] = kind.clone();     // clone() は TokenKindHandler が実装
}

// 動的記号の登録
auto SymbolStorage::defineDynamic(const std::string& key, const Base& kind) -> void {
    dynamicSymbols_[key] = kind.clone();
}

// 動的記号のクリア
auto SymbolStorage::clearDynamic() -> void {
    dynamicSymbols_.clear();
}

// --------------------------------------------------------
// 取得 lookup (Tokenizer が使う)
// --------------------------------------------------------

auto SymbolStorage::lookupStatic(const std::string& key) const -> const Base* {
    auto it = staticSymbols_.find(key);
    return (it != staticSymbols_.end()) ? ( it -> second.get() ) : nullptr;
}

auto SymbolStorage::lookupDynamic(const std::string& key) const -> const Base* {
    auto it = dynamicSymbols_.find(key);
    return (it != dynamicSymbols_.end()) ? ( it -> second.get() ) : nullptr;
}

// --------------------------------------------------------
// キー一覧 (SymbolIndex が使う)
// --------------------------------------------------------

auto SymbolStorage::staticKeys() const -> std::vector<std::string> {
    std::vector<std::string> keys;
    keys.reserve(staticSymbols_.size());
    for (auto& [k, _] : staticSymbols_) {
        keys.push_back(k);
    }
    return keys;
}

auto SymbolStorage::dynamicKeys() const -> std::vector<std::string> {
    std::vector<std::string> keys;
    keys.reserve(dynamicSymbols_.size());
    for (auto& [k, _] : dynamicSymbols_) {
        keys.push_back(k);
    }
    return keys;
}

    
} // namespace lexer
