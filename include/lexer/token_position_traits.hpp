#pragma once

namespace lexer {

// ============================================================
// position
// ============================================================

namespace position {
 
// 読み込み源
// Tags.
struct FileTag {};      // ファイルから読み込んだ位置
struct MacroTag {};     // マクロ展開元の位置
struct IncludeTag {};   // include元の位置
struct ConsoleTag {};   // 標準入力の位置

// Traits.
template<class Tag>
struct PositionTraits;  // primary template

template<>
struct PositionTraits<FileTag> {

};

template<>
struct PositionTraits<MacroTag> {

};

template<>
struct PositionTraits<IncludeTag> {

};

template<>
struct PositionTraits<ConsoleTag> {

};

} // namespace position
    
} // namespace lexer
