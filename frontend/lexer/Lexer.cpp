#include "Lexer.h"
#include <cctype>

namespace tinytensor {

Lexer::Lexer(std::string_view source, ErrorHandler& error_handler)
    : source_(source), error_handler_(error_handler) {}

bool Lexer::IsAtEnd() const {
    return current_ >= source_.length();
}

char Lexer::Advance() {
    current_++;
    location_.column++;
    return source_[current_ - 1];
}

char Lexer::Peek() const {
    if (IsAtEnd()) return '\0';
    return source_[current_];
}

char Lexer::PeekNext() const {
    if (current_ + 1 >= source_.length()) return '\0';
    return source_[current_ + 1];
}

std::string_view Lexer::GetCurrentLineSnippet() const {
    size_t line_end = current_;
    while (line_end < source_.length() && source_[line_end] != '\n') {
        line_end++;
    }
    return source_.substr(line_start_, line_end - line_start_);
}

void Lexer::SkipWhitespaceAndComments() {
    while (true) {
        char c = Peek();
        switch (c) {
            case ' ':
            case '\r':
            case '\t':
                Advance();
                break;
            case '\n':
                location_.line++;
                location_.column = 1;
                Advance();
                line_start_ = current_;
                break;
            case '/':
                if (PeekNext() == '/') {
                    while (Peek() != '\n' && !IsAtEnd()) Advance();
                } else {
                    return;
                }
                break;
            default:
                return;
        }
    }
}

Token Lexer::MakeToken(TokenType type, size_t length) {
    return Token{
        type, 
        source_.substr(current_ - length, length), 
        {location_.line, location_.column - length}
    };
}

Token Lexer::ErrorToken(const std::string& message) {
    Location err_loc = {location_.line, location_.column - 1};
    error_handler_.ReportError(message, err_loc, GetCurrentLineSnippet());
    return MakeToken(TokenType::ERROR, 1);
}

Token Lexer::Identifier() {
    size_t start = current_ - 1;
    Location start_loc = {location_.line, location_.column - 1};
    
    while (std::isalnum(Peek()) || Peek() == '_') {
        Advance();
    }
    
    size_t length = current_ - start;
    std::string_view text = source_.substr(start, length);
    
    TokenType type = TokenType::IDENTIFIER;
    if (text == "tensor") type = TokenType::KW_TENSOR;
    else if (text == "matrix") type = TokenType::KW_MATRIX;
    else if (text == "scalar") type = TokenType::KW_SCALAR;
    else if (text == "transpose") type = TokenType::KW_TRANSPOSE;
    else if (text == "matmul") type = TokenType::KW_MATMUL;
    
    return Token{type, text, start_loc};
}

Token Lexer::Number() {
    size_t start = current_ - 1;
    Location start_loc = {location_.line, location_.column - 1};
    
    while (std::isdigit(Peek())) {
        Advance();
    }
    
    if (Peek() == '.' && std::isdigit(PeekNext())) {
        Advance(); // consume '.'
        while (std::isdigit(Peek())) {
            Advance();
        }
    }
    
    size_t length = current_ - start;
    return Token{TokenType::NUMBER, source_.substr(start, length), start_loc};
}

Token Lexer::NextToken() {
    SkipWhitespaceAndComments();
    
    if (IsAtEnd()) return Token{TokenType::END_OF_FILE, "", location_};
    
    char c = Advance();
    
    if (std::isalpha(c) || c == '_') return Identifier();
    if (std::isdigit(c)) return Number();
    
    switch (c) {
        case '(': return MakeToken(TokenType::LPAREN, 1);
        case ')': return MakeToken(TokenType::RPAREN, 1);
        case '[': return MakeToken(TokenType::LBRACKET, 1);
        case ']': return MakeToken(TokenType::RBRACKET, 1);
        case '{': return MakeToken(TokenType::LBRACE, 1);
        case '}': return MakeToken(TokenType::RBRACE, 1);
        case ',': return MakeToken(TokenType::COMMA, 1);
        case ';': return MakeToken(TokenType::SEMICOLON, 1);
        case '=': return MakeToken(TokenType::ASSIGN, 1);
        case '+': return MakeToken(TokenType::PLUS, 1);
        case '-': return MakeToken(TokenType::MINUS, 1);
        case '*': return MakeToken(TokenType::STAR, 1);
        case '/': return MakeToken(TokenType::SLASH, 1);
    }
    
    return ErrorToken("Unexpected character '" + std::string(1, c) + "'");
}

std::vector<Token> Lexer::TokenizeAll() {
    std::vector<Token> tokens;
    while (true) {
        Token t = NextToken();
        tokens.push_back(t);
        if (t.type == TokenType::END_OF_FILE || t.type == TokenType::ERROR) break;
    }
    return tokens;
}

} // namespace tinytensor
