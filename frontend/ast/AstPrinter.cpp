#include "AstPrinter.h"
#include <sstream>

namespace tinytensor {

std::string AstPrinter::Print(const Stmt& stmt) {
    result_.clear();
    stmt.Accept(*this);
    return result_;
}

std::string AstPrinter::Print(const Expr& expr) {
    result_.clear();
    expr.Accept(*this);
    return result_;
}

void AstPrinter::VisitBinaryExpr(const BinaryExpr& expr) {
    Parenthesize(std::string(expr.op.lexeme), expr.left.get(), expr.right.get());
}

void AstPrinter::VisitLiteralExpr(const LiteralExpr& expr) {
    result_ += std::string(expr.value.lexeme);
}

void AstPrinter::VisitVariableExpr(const VariableExpr& expr) {
    result_ += std::string(expr.name.lexeme);
}

void AstPrinter::VisitCallExpr(const CallExpr& expr) {
    result_ += "(call " + std::string(expr.callee.lexeme);
    for (const auto& arg : expr.arguments) {
        result_ += " ";
        arg->Accept(*this);
    }
    result_ += ")";
}

void AstPrinter::VisitVarDeclStmt(const VarDeclStmt& stmt) {
    result_ += "(decl " + std::string(stmt.type.lexeme) + " " + std::string(stmt.name.lexeme);
    if (stmt.initializer) {
        result_ += " = ";
        stmt.initializer->Accept(*this);
    }
    result_ += ")";
}

void AstPrinter::VisitExprStmt(const ExprStmt& stmt) {
    result_ += "(expr_stmt ";
    stmt.expr->Accept(*this);
    result_ += ")";
}

// Helper for formatting recursive parenthesized (Lisp-style) output
template<typename... Args>
void AstPrinter::Parenthesize(const std::string& name, Args... args) {
    result_ += "(" + name;
    
    auto handleArg = [this](auto* expr) {
        result_ += " ";
        expr->Accept(*this);
    };
    
    (handleArg(args), ...);
    
    result_ += ")";
}

} // namespace tinytensor
