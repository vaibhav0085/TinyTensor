#pragma once

#include <string>
#include <unordered_map>
#include <optional>
#include "../lexer/Token.h"

namespace tinytensor {

class SymbolTable {
public:
    SymbolTable() = default;

    // Defines a new variable in the current scope
    bool Define(const std::string& name, TokenType type) {
        if (symbols.find(name) != symbols.end()) {
            return false; // Already defined in this scope
        }
        symbols[name] = type;
        return true;
    }

    // Resolves a variable to find its type
    std::optional<TokenType> Resolve(const std::string& name) const {
        auto it = symbols.find(name);
        if (it != symbols.end()) {
            return it->second;
        }
        return std::nullopt;
    }

    const std::unordered_map<std::string, TokenType>& GetSymbols() const {
        return symbols;
    }

private:
    // Maps variable names to their type (KW_SCALAR, KW_TENSOR, KW_MATRIX)
    std::unordered_map<std::string, TokenType> symbols;
};

} // namespace tinytensor
