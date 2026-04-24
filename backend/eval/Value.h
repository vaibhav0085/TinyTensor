#pragma once

#include <vector>
#include <variant>
#include <stdexcept>
#include <string>
#include <iostream>

namespace tinytensor {

class Value {
public:
    using MatrixType = std::vector<std::vector<double>>;
    
    // Store either double or Matrix
    std::variant<double, MatrixType> data;
    
    Value() : data(0.0) {}
    Value(double val) : data(val) {}
    Value(MatrixType mat) : data(mat) {}
    
    bool IsScalar() const { return std::holds_alternative<double>(data); }
    bool IsMatrix() const { return std::holds_alternative<MatrixType>(data); }
    
    double AsScalar() const { return std::get<double>(data); }
    const MatrixType& AsMatrix() const { return std::get<MatrixType>(data); }
    
    std::string ToString() const {
        if (IsScalar()) {
            return std::to_string(AsScalar());
        } else {
            const auto& mat = AsMatrix();
            std::string res = "[\n";
            for (const auto& row : mat) {
                res += "  [";
                for (size_t i = 0; i < row.size(); ++i) {
                    res += std::to_string(row[i]) + (i < row.size() - 1 ? ", " : "");
                }
                res += "]\n";
            }
            res += "]";
            return res;
        }
    }
};

} // namespace tinytensor
