#pragma once

#include <string_view>
#include <concepts>
#include <optional>
#include <span>


namespace lexer {

template<class T, class Kind>
concept StaticRegistrable =
requires(
    Kind             kind,      // Kind example"TokenKind"
    std::string_view key        // unordered_map の key
) {
    // 静的記号の登録 (static)
    { T::defineStatic(key, kind)  } -> std::same_as<void>;
    // 問い合わせ
    { T::definedStatic(key) } -> std::same_as<std::optional<Kind>>;    
};

template<class T, class Kind>
concept DynamicRegistrable =
requires(
    Kind             kind,      // exapmle "TokenKind" 
    std::string_view key        // unordered_map の key
) {
    // 動的記号の登録 (dynamic) 
    { T::defineDynamic(key, kind) } -> std::same_as<void>;
    // 問い合わせ
    { T::definedDynamic(key) } -> std::same_as<std::optional<Kind>>;    
    // 動的記号のクリア
    { T::clearDynamic() } -> std::same_as<void>;
};
/**
 * @brief SymbolRegistrable
 * @details シンボルを登録・取得できる能力を持つ型
 *          - SymbolPolicy は静的記号を登録できる
 *          - SymbolPolicy は動的記号を登録できる
 *          - SymbolPolicy は TokenKind を返却
 *          - Tokenizer は TokenKind の構造を知らなくていい
 * @note    未登録キーにアクセス -> std::optnulを返す
 * @tparam T 
 * @tparam Kind
 */
template<class T, class Kind>
concept Registrable = StaticRegistrable<T, Kind> && DynamicRegistrable<T, Kind>;

// 逆引き
template<class T, class Kind>
concept NameQueryable = requires(Kind kind) {
    { T::nameOf(kind) } -> std::same_as<std::string_view>;
};

// 静的記号の列挙
template<class T>
concept StaticSymbolEnumerable = requires {
    { T::staticSymbols() } -> std::same_as<std::span<const std::string_view>>;
};

// 最長一致探索
template<class T, class Kind>
concept LongestMatchable =
requires(std::string_view key) {
    { T::longestStaticMatch(key) }
        -> std::same_as<std::optional<std::pair<std::string_view, Kind>>>;
};

} // namespace symbol