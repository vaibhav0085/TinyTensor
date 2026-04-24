#pragma once

#include <string>
#include "../ast/AST.h"

namespace tinytensor {

class AstPrinter : public AstVisitor {
public:
    std::string Print(const Stmt& stmt);
    std::string Print(const Expr& expr);

    void VisitBinaryExpr(const BinaryExpr& expr) override;
    void VisitLiteralExpr(const LiteralExpr& expr) override;
    void VisitVariableExpr(const VariableExpr& expr) override;
    void VisitCallExpr(const CallExpr& expr) override;
    
    void VisitVarDeclStmt(const VarDeclStmt& stmt) override;
    void VisitExprStmt(const ExprStmt& stmt) override;

private:
    std::string result_;
    
    template<typename... Args>
    void Parenthesize(const std::string& name, Args... args);
};

} // namespace tinytensor
