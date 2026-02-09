#pragma once

namespace lexer {

// 読み込み源

struct FileTag {};      // filename, pos, line, colume
struct FolderTag {};    // foldername, filename, pos, line, colum
struct StringTag {};    // pos, line, colum
struct ConsoleTag {};   // pos, line, colum
    
} // namespace lexer
