#pragma once

namespace lexer {

// ------------------------------------------------------------
// ExtensionalTag の基底
// ------------------------------------------------------------

struct NoExtensionalTag {};

// ------------------------------------------------------------
// ExtID
// ------------------------------------------------------------

enum class ExtID {
    None = 0,
    // ユーザが追加する
    // Example1,
    // Example2,
};

// ------------------------------------------------------------
// extIdOf<T>() : 拡張タグ → ID の constexpr マッピング
// ------------------------------------------------------------

template<class E>
constexpr auto extIdOf() -> ExtID {
    return ExtID::None;
}

// ユーザが自由に特殊化できる
// template<>
// constexpr auto extIdOf<MyExtTag>() -> ExtID {
//     return ExtID::Example1;
// }

} // namespace lexer