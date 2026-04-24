#pragma once

#include <string_view>
#include <string>

namespace tinytensor {

enum class TokenType {
    // Keywords
    KW_TENSOR,
    KW_MATRIX,
    KW_SCALAR,
    KW_TRANSPOSE,
    KW_MATMUL,

    // Identifiers and Literals
    IDENTIFIER,
    NUMBER,

    // Operators
    ASSIGN,     // =
    PLUS,       // +
    MINUS,      // -
    STAR,       // *
    SLASH,      // /

    // Punctuation
    LPAREN,     // (
    RPAREN,     // )
    LBRACKET,   // [
    RBRACKET,   // ]
    LBRACE,     // {
    RBRACE,     // }
    COMMA,      // ,
    SEMICOLON,  // ;

    // Special
    END_OF_FILE,
    ERROR
};

struct Location {
    size_t line = 1;
    size_t column = 1;
};

struct Token {
    TokenType type;
    std::string_view lexeme;
    Location location;

    std::string ToString() const;
};

std::string ToString(TokenType type);

} // namespace tinytensor
