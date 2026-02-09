#pragma once

#include <string_view>
#include <vector>

#include "token.hpp"
#include "symbol_storage.hpp"
#include "key_list.hpp"

namespace lexer {

class Tokenizer {
public:
    Tokenizer(const SymbolStorage& storage, std::string_view input);

    auto tokenize() -> std::vector<Token>;


private:
    auto skipWhiteSpace() -> void;
    auto matchSymbol() -> std::optional<Token>;
    auto matchIdentifier() -> std::optional<Token>;
    auto matchNumber() -> std::optional<Token>;
    auto startsWith(std::string_view key) const -> bool;
    auto advance() -> void;
    auto advanceLine() -> void;
    static auto isAlpha(char c) -> bool;
    static auto isAlnum(char c) -> bool;
    static auto isDigit(char c) -> bool;

    const SymbolStorage& storage_;
    KeyList keys_;
    std::string_view input_;

    std::size_t pos_;
    std::size_t line_;
    std::size_t colum_;

};

    
} // namespace lexer
