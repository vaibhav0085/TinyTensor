#include "Parser.h"

namespace tinytensor {

Parser::Parser(const std::vector<Token>& tokens, ErrorHandler& error_handler)
    : tokens_(tokens), error_handler_(error_handler) {}

std::vector<std::unique_ptr<Stmt>> Parser::Parse() {
    std::vector<std::unique_ptr<Stmt>> statements;
    while (!IsAtEnd()) {
        if (auto decl = Declaration()) {
            statements.push_back(std::move(decl));
        }
    }
    return statements;
}

// --- Statements --- 

std::unique_ptr<Stmt> Parser::Declaration() {
    try {
        if (Match({TokenType::KW_TENSOR, TokenType::KW_MATRIX, TokenType::KW_SCALAR})) {
            return VarDeclaration();
        }
        return Statement();
    } catch (const std::runtime_error&) {
        Synchronize();
        return nullptr;
    }
}

std::unique_ptr<Stmt> Parser::VarDeclaration() {
    Token type = Previous();
    Token name = Consume(TokenType::IDENTIFIER, "Expect variable name.");

    std::unique_ptr<Expr> initializer = nullptr;
    if (Match({TokenType::ASSIGN})) {
        initializer = Expression();
    }

    Consume(TokenType::SEMICOLON, "Expect ';' after variable declaration.");
    return std::make_unique<VarDeclStmt>(type, name, std::move(initializer));
}

std::unique_ptr<Stmt> Parser::Statement() {
    return ExpressionStatement();
}

std::unique_ptr<Stmt> Parser::ExpressionStatement() {
    std::unique_ptr<Expr> expr = Expression();
    Consume(TokenType::SEMICOLON, "Expect ';' after expression.");
    return std::make_unique<ExprStmt>(std::move(expr));
}

// --- Expressions --- 

std::unique_ptr<Expr> Parser::Expression() {
    return Term();
}

std::unique_ptr<Expr> Parser::Term() {
    std::unique_ptr<Expr> expr = Factor();

    while (Match({TokenType::PLUS, TokenType::MINUS})) {
        Token op = Previous();
        std::unique_ptr<Expr> right = Factor();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::Factor() {
    std::unique_ptr<Expr> expr = Call();

    while (Match({TokenType::STAR, TokenType::SLASH})) {
        Token op = Previous();
        std::unique_ptr<Expr> right = Call();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::Call() {
    std::unique_ptr<Expr> expr = Primary();

    while (true) {
        if (Match({TokenType::LPAREN})) {
            // Function call
            VariableExpr* varExpr = dynamic_cast<VariableExpr*>(expr.get());
            if (!varExpr) {
                // If it isn't an identifier we can't call it in Phase 2
                ReportError(Previous(), "Can only call functions or variables.");
                throw std::runtime_error("Parse error");
            }
            
            Token callee = varExpr->name;
            std::vector<std::unique_ptr<Expr>> arguments;
            
            if (!Check(TokenType::RPAREN)) {
                do {
                    arguments.push_back(Expression());
                } while (Match({TokenType::COMMA}));
            }
            
            Consume(TokenType::RPAREN, "Expect ')' after arguments.");
            expr = std::make_unique<CallExpr>(callee, std::move(arguments));
        } else {
            break;
        }
    }

    return expr;
}

std::unique_ptr<Expr> Parser::Primary() {
    if (Match({TokenType::NUMBER})) {
        return std::make_unique<LiteralExpr>(Previous());
    }

    if (Match({TokenType::KW_MATRIX})) {
        // Handle `matrix[10, 10]` syntax parsing for phase 2.
        if (Match({TokenType::LBRACKET})) {
            Token matrixLabel = {TokenType::KW_MATRIX, "matrix", Previous().location};
            std::vector<std::unique_ptr<Expr>> arguments;
            
            if (!Check(TokenType::RBRACKET)) {
                do {
                    arguments.push_back(Expression());
                } while (Match({TokenType::COMMA}));
            }
            Consume(TokenType::RBRACKET, "Expect ']' after matrix dimensions.");
            
            return std::make_unique<CallExpr>(matrixLabel, std::move(arguments));
        }
        return std::make_unique<VariableExpr>(Previous());
    }

    if (Match({TokenType::IDENTIFIER, TokenType::KW_MATMUL, TokenType::KW_TRANSPOSE})) {
        return std::make_unique<VariableExpr>(Previous());
    }

    if (Match({TokenType::LPAREN})) {
        std::unique_ptr<Expr> expr = Expression();
        Consume(TokenType::RPAREN, "Expect ')' after expression.");
        return expr;
    }

    ReportError(Peek(), "Expect expression.");
    throw std::runtime_error("Parse error.");
}

// --- Helpers ---

bool Parser::Match(std::initializer_list<TokenType> types) {
    for (TokenType type : types) {
        if (Check(type)) {
            Advance();
            return true;
        }
    }
    return false;
}

bool Parser::Check(TokenType type) const {
    if (IsAtEnd()) return false;
    return Peek().type == type;
}

Token Parser::Advance() {
    if (!IsAtEnd()) current_++;
    return Previous();
}

Token Parser::Peek() const {
    return tokens_[current_];
}

Token Parser::Previous() const {
    return tokens_[current_ - 1];
}

bool Parser::IsAtEnd() const {
    return Peek().type == TokenType::END_OF_FILE;
}

Token Parser::Consume(TokenType type, const std::string& message) {
    if (Check(type)) return Advance();
    ReportError(Peek(), message);
    throw std::runtime_error("Parse error");
}

void Parser::ReportError(const Token& token, const std::string& message) {
    error_handler_.ReportError(message, token.location, "[Parser Error Snippet Unavailable]");
}

void Parser::Synchronize() {
    Advance();
    while (!IsAtEnd()) {
        if (Previous().type == TokenType::SEMICOLON) return;
        switch (Peek().type) {
            case TokenType::KW_TENSOR:
            case TokenType::KW_MATRIX:
            case TokenType::KW_SCALAR:
                return;
            default:
                break;
        }
        Advance();
    }
}

} // namespace tinytensor
