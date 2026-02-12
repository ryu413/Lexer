#pragma once

// ============================================================
//  char8_t / u8string の互換性吸収
// ============================================================
//
// MSVC STL (clang-cl / MSVC) → std::u8string は char8_t ベース
// MinGW g++ (libstdc++)      → std::u8string は unsigned char ベース
//
// この差を吸収するために、共通の u8char / u8string_view を定義する。
// ============================================================

#include <string>
#include <string_view>

#if defined(_MSC_VER)
// ----------------------------------------------
// MSVC / clang-cl / clang + MSVC STL
// ----------------------------------------------
using u8char = char8_t;
using u8string = std::u8string;
using u8string_view = std::u8string_view;

#else
// ----------------------------------------------
// MinGW g++ / libstdc++
// ----------------------------------------------
using u8char = unsigned char;

// libstdc++ の std::u8string は std::basic_string<unsigned char>
using u8string = std::basic_string<unsigned char>;
using u8string_view = std::basic_string_view<unsigned char>;

#endif

// ============================================================
//  補助関数：UTF-8 リテラルを共通型に変換
// ============================================================
//
// u8"abc" は MSVC では char8_t[]、MinGW では unsigned char[]。
// これを共通の u8string に変換する。
// ============================================================

inline u8string to_u8string(const char8_t* s) {
#if defined(_MSC_VER)
    return u8string{s};
#else
    // MinGW: char8_t → unsigned char に変換
    const unsigned char* p = reinterpret_cast<const unsigned char*>(s);
    return u8string{p, p + std::char_traits<char8_t>::length(s)};
#endif
}
/*
使用例\
#include "char_compat.hpp"
u8string s = to_u8string(u8"hello");
 */