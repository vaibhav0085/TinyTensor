#pragma once

#include <vector>
#include <memory>
#include <stdexcept>
#include "../lexer/Token.h"
#include "../error/ErrorHandler.h"
#include "../ast/AST.h"

namespace tinytensor {

class Parser {
public:
    Parser(const std::vector<Token>& tokens, ErrorHandler& error_handler);
    
    std::vector<std::unique_ptr<Stmt>> Parse();

private:
    const std::vector<Token>& tokens_;
    ErrorHandler& error_handler_;
    size_t current_ = 0;

    // Recursive Descent Core
    std::unique_ptr<Stmt> Declaration();
    std::unique_ptr<Stmt> VarDeclaration();
    std::unique_ptr<Stmt> Statement();
    std::unique_ptr<Stmt> ExpressionStatement();

    std::unique_ptr<Expr> Expression();
    std::unique_ptr<Expr> Term();
    std::unique_ptr<Expr> Factor();
    std::unique_ptr<Expr> Call();
    std::unique_ptr<Expr> Primary();

    // Helpers
    bool Match(std::initializer_list<TokenType> types);
    bool Check(TokenType type) const;
    Token Advance();
    Token Peek() const;
    Token Previous() const;
    bool IsAtEnd() const;
    
    Token Consume(TokenType type, const std::string& message);
    void ReportError(const Token& token, const std::string& message);
    void Synchronize(); // For error recovery
};

} // namespace tinytensor
