#pragma once

#include <vector>
#include <memory>
#include "../ast/AST.h"
#include "SymbolTable.h"
#include "../error/ErrorHandler.h"

namespace tinytensor {

class SemanticAnalyzer : public AstVisitor {
public:
    SemanticAnalyzer(ErrorHandler& error_handler);

    void Analyze(const std::vector<std::unique_ptr<Stmt>>& statements);

    void VisitBinaryExpr(const BinaryExpr& expr) override;
    void VisitLiteralExpr(const LiteralExpr& expr) override;
    void VisitVariableExpr(const VariableExpr& expr) override;
    void VisitCallExpr(const CallExpr& expr) override;
    
    void VisitVarDeclStmt(const VarDeclStmt& stmt) override;
    void VisitExprStmt(const ExprStmt& stmt) override;

    const SymbolTable& GetSymbolTable() const { return symbol_table_; }

private:
    ErrorHandler& error_handler_;
    SymbolTable symbol_table_;
    
    // Result of the last visited expression
    TokenType current_expr_type_;

    void ReportError(const std::string& message, const Token& token);
};

} // namespace tinytensor
