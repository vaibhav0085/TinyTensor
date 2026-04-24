#pragma once

#include <memory>
#include <vector>
#include <string>
#include <string_view>
#include "../lexer/Token.h"

namespace tinytensor {

// Forward declarations for visitors
class BinaryExpr;
class LiteralExpr;
class VariableExpr;
class CallExpr;
class VarDeclStmt;
class ExprStmt;

// The Visitor interface
class AstVisitor {
public:
    virtual ~AstVisitor() = default;
    
    // Expressions
    virtual void VisitBinaryExpr(const BinaryExpr& expr) = 0;
    virtual void VisitLiteralExpr(const LiteralExpr& expr) = 0;
    virtual void VisitVariableExpr(const VariableExpr& expr) = 0;
    virtual void VisitCallExpr(const CallExpr& expr) = 0;
    
    // Statements
    virtual void VisitVarDeclStmt(const VarDeclStmt& stmt) = 0;
    virtual void VisitExprStmt(const ExprStmt& stmt) = 0;
};

// Base AST Node classes
class Expr {
public:
    virtual ~Expr() = default;
    virtual void Accept(AstVisitor& visitor) const = 0;
};

class Stmt {
public:
    virtual ~Stmt() = default;
    virtual void Accept(AstVisitor& visitor) const = 0;
};

// --- Expressions ---

class BinaryExpr : public Expr {
public:
    BinaryExpr(std::unique_ptr<Expr> left, Token op, std::unique_ptr<Expr> right)
        : left(std::move(left)), op(op), right(std::move(right)) {}
        
    void Accept(AstVisitor& visitor) const override { visitor.VisitBinaryExpr(*this); }

    std::unique_ptr<Expr> left;
    Token op;
    std::unique_ptr<Expr> right;
};

class LiteralExpr : public Expr {
public:
    LiteralExpr(Token value) : value(value) {}
    
    void Accept(AstVisitor& visitor) const override { visitor.VisitLiteralExpr(*this); }
    
    Token value;
};

class VariableExpr : public Expr {
public:
    VariableExpr(Token name) : name(name) {}
    
    void Accept(AstVisitor& visitor) const override { visitor.VisitVariableExpr(*this); }
    
    Token name;
};

class CallExpr : public Expr {
public:
    CallExpr(Token callee, std::vector<std::unique_ptr<Expr>> arguments)
        : callee(callee), arguments(std::move(arguments)) {}
        
    void Accept(AstVisitor& visitor) const override { visitor.VisitCallExpr(*this); }
    
    Token callee;
    std::vector<std::unique_ptr<Expr>> arguments;
};

// --- Statements ---

class VarDeclStmt : public Stmt {
public:
    VarDeclStmt(Token type, Token name, std::unique_ptr<Expr> initializer)
        : type(type), name(name), initializer(std::move(initializer)) {}
        
    void Accept(AstVisitor& visitor) const override { visitor.VisitVarDeclStmt(*this); }
    
    Token type;
    Token name;
    std::unique_ptr<Expr> initializer; // Can be null
};

class ExprStmt : public Stmt {
public:
    ExprStmt(std::unique_ptr<Expr> expr)
        : expr(std::move(expr)) {}
        
    void Accept(AstVisitor& visitor) const override { visitor.VisitExprStmt(*this); }
    
    std::unique_ptr<Expr> expr;
};

} // namespace tinytensor
