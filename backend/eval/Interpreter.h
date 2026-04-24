#pragma once

#include <vector>
#include <memory>
#include <unordered_map>
#include <stdexcept>
#include "../../frontend/ast/AST.h"
#include "Value.h"
#include "../../frontend/error/ErrorHandler.h"

namespace tinytensor {

class Interpreter : public AstVisitor {
public:
    Interpreter(ErrorHandler& error_handler);

    void Interpret(const std::vector<std::unique_ptr<Stmt>>& statements);

    void VisitBinaryExpr(const BinaryExpr& expr) override;
    void VisitLiteralExpr(const LiteralExpr& expr) override;
    void VisitVariableExpr(const VariableExpr& expr) override;
    void VisitCallExpr(const CallExpr& expr) override;
    
    void VisitVarDeclStmt(const VarDeclStmt& stmt) override;
    void VisitExprStmt(const ExprStmt& stmt) override;
    
    // Provides access to memory for testing/output
    const std::unordered_map<std::string, Value>& GetEnvironment() const { return environment_; }

private:
    ErrorHandler& error_handler_;
    std::unordered_map<std::string, Value> environment_;
    
    Value current_val_;

    void ReportError(const std::string& message, const Token& token);
};

} // namespace tinytensor
