#include "Interpreter.h"
#include <string>

namespace tinytensor {

Interpreter::Interpreter(ErrorHandler& error_handler) 
    : error_handler_(error_handler) {}

void Interpreter::Interpret(const std::vector<std::unique_ptr<Stmt>>& statements) {
    try {
        for (const auto& stmt : statements) {
            if (stmt) {
                stmt->Accept(*this);
            }
        }
    } catch (const std::runtime_error& e) {
        // Stop interpretation on runtime error
    }
}

void Interpreter::ReportError(const std::string& message, const Token& token) {
    error_handler_.ReportError("Runtime Error: " + message, token.location, std::string(token.lexeme));
    throw std::runtime_error(message);
}

void Interpreter::VisitBinaryExpr(const BinaryExpr& expr) {
    expr.left->Accept(*this);
    Value left = current_val_;
    
    expr.right->Accept(*this);
    Value right = current_val_;
    
    if (left.IsScalar() && right.IsScalar()) {
        double l = left.AsScalar();
        double r = right.AsScalar();
        switch (expr.op.type) {
            case TokenType::PLUS: current_val_ = Value(l + r); break;
            case TokenType::MINUS: current_val_ = Value(l - r); break;
            case TokenType::STAR: current_val_ = Value(l * r); break;
            case TokenType::SLASH: 
                if (r == 0) ReportError("Division by zero.", expr.op);
                current_val_ = Value(l / r); 
                break;
            default: ReportError("Unknown binary operator.", expr.op);
        }
    } else {
        ReportError("Matrix binary operators like +,- are not yet implemented natively.", expr.op);
    }
}

void Interpreter::VisitLiteralExpr(const LiteralExpr& expr) {
    try {
        current_val_ = Value(std::stod(std::string(expr.value.lexeme)));
    } catch (...) {
        ReportError("Invalid number format.", expr.value);
    }
}

void Interpreter::VisitVariableExpr(const VariableExpr& expr) {
    std::string name(expr.name.lexeme);
    if (environment_.find(name) == environment_.end()) {
         ReportError("Undefined variable '" + name + "' during runtime.", expr.name);
    }
    current_val_ = environment_[name];
}

void Interpreter::VisitCallExpr(const CallExpr& expr) {
    std::string callee(expr.callee.lexeme);
    
    if (callee == "matrix") {
        if (expr.arguments.size() == 2) {
            expr.arguments[0]->Accept(*this);
            double rows = current_val_.AsScalar();
            expr.arguments[1]->Accept(*this);
            double cols = current_val_.AsScalar();
            
            // Dummy matrix filler with 1.0 everywhere for simplicity in testing
            Value::MatrixType mat(static_cast<size_t>(rows), std::vector<double>(static_cast<size_t>(cols), 1.0));
            current_val_ = Value(mat);
        }
    } else if (callee == "transpose") {
        expr.arguments[0]->Accept(*this);
        if (current_val_.IsMatrix()) {
            const auto& mat = current_val_.AsMatrix();
            if (mat.empty() || mat[0].empty()) {
                current_val_ = Value(mat);
            } else {
                size_t R = mat.size();
                size_t C = mat[0].size();
                Value::MatrixType T(C, std::vector<double>(R));
                for (size_t r = 0; r < R; ++r) {
                    for (size_t c = 0; c < C; ++c) {
                        T[c][r] = mat[r][c];
                    }
                }
                current_val_ = Value(T);
            }
        }
    } else if (callee == "matmul") {
        expr.arguments[0]->Accept(*this);
        Value A = current_val_;
        expr.arguments[1]->Accept(*this);
        Value B = current_val_;
        
        if (A.IsMatrix() && B.IsMatrix()) {
            const auto& matA = A.AsMatrix();
            const auto& matB = B.AsMatrix();
            
            size_t A_R = matA.size();
            size_t A_C = matA[0].size();
            size_t B_R = matB.size();
            size_t B_C = matB[0].size();
            
            if (A_C != B_R) {
                 ReportError("Matmul dimension mismatch. A columns must equal B rows.", expr.callee);
            }
            Value::MatrixType res(A_R, std::vector<double>(B_C, 0.0));
            
            for (size_t i = 0; i < A_R; ++i) {
                for (size_t j = 0; j < B_C; ++j) {
                    for (size_t k = 0; k < A_C; ++k) {
                        res[i][j] += matA[i][k] * matB[k][j];
                    }
                }
            }
            current_val_ = Value(res);
        }
    }
}

void Interpreter::VisitVarDeclStmt(const VarDeclStmt& stmt) {
    if (stmt.initializer) {
        stmt.initializer->Accept(*this);
        environment_[std::string(stmt.name.lexeme)] = current_val_;
    } else {
        environment_[std::string(stmt.name.lexeme)] = Value();
    }
}

void Interpreter::VisitExprStmt(const ExprStmt& stmt) {
    if (stmt.expr) {
        stmt.expr->Accept(*this);
    }
}

} // namespace tinytensor
