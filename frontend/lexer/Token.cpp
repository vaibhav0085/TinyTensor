#include "Token.h"

namespace tinytensor {

std::string ToString(TokenType type) {
    switch (type) {
        case TokenType::KW_TENSOR: return "KW_TENSOR";
        case TokenType::KW_MATRIX: return "KW_MATRIX";
        case TokenType::KW_SCALAR: return "KW_SCALAR";
        case TokenType::KW_TRANSPOSE: return "KW_TRANSPOSE";
        case TokenType::KW_MATMUL: return "KW_MATMUL";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::ASSIGN: return "ASSIGN";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACKET: return "LBRACKET";
        case TokenType::RBRACKET: return "RBRACKET";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::COMMA: return "COMMA";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::END_OF_FILE: return "END_OF_FILE";
        case TokenType::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

std::string Token::ToString() const {
    return std::string("[") + tinytensor::ToString(type) + "] '" + std::string(lexeme) + 
           "' @ " + std::to_string(location.line) + ":" + std::to_string(location.column);
}

} // namespace tinytensor
