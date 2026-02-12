#include "lexer/key_list.hpp"
#include "lexer/symbol_storage.hpp"
#include <algorithm>
#include <ranges>

namespace lexer {

KeyList::KeyList(const SymbolStorage& storage) {
    build(storage);
}

auto KeyList::build(const SymbolStorage& storage) -> void {
    keys_.clear();

    // 1. 静的 + 動的キーを統合
    {
        auto s = storage.staticKeys();
        auto d = storage.dynamicKeys();
        
        // keys_::sizeを予約
        keys_.reserve(s.size() + d.size());
        keys_.insert(keys_.end(), s.begin(), s.end());
        keys_.insert(keys_.end(), d.begin(), d.end());
    }

    // 2. 長さ降順にソート
    sortByLength(keys_);

    // 3. 重複削除
    // ※ 長さ順ソート後でも、キーの文字列が同じなら削除して問題なし
    keys_.erase(
        std::unique(keys_.begin(), keys_.end()),
        keys_.end()
    );
}

auto KeyList::keys() const -> const std::vector<std::string>& {
    return keys_;
}

auto KeyList::sortByLength(std::vector<std::string>& keys) -> void {
    std::ranges::sort(
        keys,
        std::ranges::greater{},     // 降順 (長い順)
        &std::string::size          // projection : size
    );
}

} // namespace lexer