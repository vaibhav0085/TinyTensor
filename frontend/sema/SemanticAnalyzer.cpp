#include "SemanticAnalyzer.h"
#include <stdexcept>

namespace tinytensor {

SemanticAnalyzer::SemanticAnalyzer(ErrorHandler& error_handler) 
    : error_handler_(error_handler), current_expr_type_(TokenType::ERROR) {}

void SemanticAnalyzer::Analyze(const std::vector<std::unique_ptr<Stmt>>& statements) {
    for (const auto& stmt : statements) {
        if (stmt) {
            stmt->Accept(*this);
        }
    }
}

void SemanticAnalyzer::ReportError(const std::string& message, const Token& token) {
    // Provide an empty/partial line snippet since evaluating it natively would require the source array to be available locally
    error_handler_.ReportError("Semantic Error: " + message, token.location, std::string(token.lexeme));
}

void SemanticAnalyzer::VisitBinaryExpr(const BinaryExpr& expr) {
    expr.left->Accept(*this);
    TokenType left_type = current_expr_type_;
    
    expr.right->Accept(*this);
    TokenType right_type = current_expr_type_;
    
    // Require same types for binary operations for strict typing in TinyTensor
    if (left_type != TokenType::ERROR && right_type != TokenType::ERROR) {
        if (left_type != right_type) {
            ReportError("Type mismatch in binary expression. Cannot perform operations on differing types natively.", expr.op);
            current_expr_type_ = TokenType::ERROR;
            return;
        }
    }
    
    current_expr_type_ = left_type;
}

void SemanticAnalyzer::VisitLiteralExpr(const LiteralExpr& expr) {
    // Numbers are implicitly scalars
    current_expr_type_ = TokenType::KW_SCALAR;
}

void SemanticAnalyzer::VisitVariableExpr(const VariableExpr& expr) {
    auto type_opt = symbol_table_.Resolve(std::string(expr.name.lexeme));
    if (!type_opt) {
        ReportError("Undefined variable '" + std::string(expr.name.lexeme) + "'.", expr.name);
        current_expr_type_ = TokenType::ERROR;
    } else {
        current_expr_type_ = *type_opt;
    }
}

void SemanticAnalyzer::VisitCallExpr(const CallExpr& expr) {
    std::string callee(expr.callee.lexeme);
    
    if (callee == "matmul") {
        if (expr.arguments.size() != 2) {
            ReportError("matmul expects exactly 2 arguments.", expr.callee);
        }
        for (const auto& arg : expr.arguments) {
            arg->Accept(*this);
            if (current_expr_type_ == TokenType::KW_SCALAR) {
                ReportError("matmul arguments must be matrix or tensor, not scalar.", expr.callee);
            }
        }
        current_expr_type_ = TokenType::KW_MATRIX; // output of matmul is matrix
    } else if (callee == "transpose") {
        if (expr.arguments.size() != 1) {
            ReportError("transpose expects exactly 1 argument.", expr.callee);
        }
        if (!expr.arguments.empty()) {
            expr.arguments[0]->Accept(*this);
            if (current_expr_type_ == TokenType::KW_SCALAR) {
                 ReportError("transpose argument must be matrix or tensor, not scalar.", expr.callee);
            }
        }
        current_expr_type_ = TokenType::KW_MATRIX;
    } else if (callee == "matrix") {
        current_expr_type_ = TokenType::KW_MATRIX;
    } else {
        ReportError("Unknown built-in function '" + callee + "'.", expr.callee);
        current_expr_type_ = TokenType::ERROR;
    }
}

void SemanticAnalyzer::VisitVarDeclStmt(const VarDeclStmt& stmt) {
    std::string var_name(stmt.name.lexeme);
    TokenType declared_type = stmt.type.type; // KW_SCALAR, KW_MATRIX, KW_TENSOR
    
    if (stmt.initializer) {
        stmt.initializer->Accept(*this);
        
        if (current_expr_type_ != TokenType::ERROR && current_expr_type_ != declared_type) {
            // Treat matrix/tensor interchangeably for this basic DSL iteration
            if ((declared_type == TokenType::KW_TENSOR && current_expr_type_ == TokenType::KW_MATRIX) ||
                (declared_type == TokenType::KW_MATRIX && current_expr_type_ == TokenType::KW_TENSOR)) {
                // allow
            } else {
                ReportError("Initialization type mismatch. Cannot initialize '" + var_name + "' with this expression.", stmt.name);
            }
        }
    }
    
    if (!symbol_table_.Define(var_name, declared_type)) {
        ReportError("Variable '" + var_name + "' is already defined in this scope.", stmt.name);
    }
}

void SemanticAnalyzer::VisitExprStmt(const ExprStmt& stmt) {
    if (stmt.expr) {
        stmt.expr->Accept(*this);
    }
}

} // namespace tinytensor
