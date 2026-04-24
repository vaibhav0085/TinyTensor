#pragma once

#include <string_view>
#include <vector>
#include "Token.h"
#include "../error/ErrorHandler.h"

namespace tinytensor {

class Lexer {
public:
    Lexer(std::string_view source, ErrorHandler& error_handler);

    // Core streaming interface
    Token NextToken();
    
    // Helper to completely tokenize source
    std::vector<Token> TokenizeAll();

private:
    std::string_view source_;
    ErrorHandler& error_handler_;
    
    size_t current_ = 0;
    Location location_{1, 1};
    size_t line_start_ = 0;

    // Stream operations
    bool IsAtEnd() const;
    char Advance();
    char Peek() const;
    char PeekNext() const;

    // Helpers
    void SkipWhitespaceAndComments();
    std::string_view GetCurrentLineSnippet() const;

    Token Number();
    Token Identifier();
    Token MakeToken(TokenType type, size_t length);
    Token ErrorToken(const std::string& message);
};

} // namespace tinytensor
