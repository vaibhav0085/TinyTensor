#include <iostream>
#include <fstream>
#include <sstream>
#include <string_view>
#include <string>
#include "frontend/lexer/Lexer.h"
#include "frontend/error/ErrorHandler.h"
#include "frontend/parser/Parser.h"
#include "frontend/ast/AstPrinter.h"
#include "frontend/sema/SemanticAnalyzer.h"
#include "backend/eval/Interpreter.h"

// Helper function to escape strings for JSON
std::string EscapeJSON(const std::string& s) {
    std::string res;
    for (char c : s) {
        if (c == '"') res += "\\\"";
        else if (c == '\\') res += "\\\\";
        else if (c == '\b') res += "\\b";
        else if (c == '\f') res += "\\f";
        else if (c == '\n') res += "\\n";
        else if (c == '\r') res += "\\r";
        else if (c == '\t') res += "\\t";
        else res += c;
    }
    return res;
}

int main(int argc, char* argv[]) {
    std::string source_str;
    if (argc > 1) {
        std::ifstream file(argv[1]);
        if (!file.is_open()) {
            std::cerr << "Could not open file " << argv[1] << "\n";
            return 1;
        }
        std::ostringstream ss;
        ss << file.rdbuf();
        source_str = ss.str();
    } else {
        source_str = 
            "tensor A = matrix[10, 10];\n"
            "tensor B = matrix[10, 10];\n"
            "tensor C = matmul(A, transpose(B));\n"
            "scalar x = 3.14 + 2 * 5;\n";
    }

    std::string_view source = source_str;

    tinytensor::ErrorHandler error_handler;
    tinytensor::Lexer lexer(source, error_handler);

    std::vector<tinytensor::Token> tokens = lexer.TokenizeAll();
    
    tinytensor::Parser parser(tokens, error_handler);
    std::vector<std::unique_ptr<tinytensor::Stmt>> statements = parser.Parse();

    if (error_handler.HasErrors()) {
        std::cout << "{\"error\": \"Parsing Error\", \"details\": \"Check standard error stream\"}\n";
        error_handler.PrintErrors();
        return 1;
    }

    tinytensor::SemanticAnalyzer analyzer(error_handler);
    analyzer.Analyze(statements);

    if (error_handler.HasErrors()) {
        std::cout << "{\"error\": \"Semantic Error\", \"details\": \"Check standard error stream\"}\n";
        error_handler.PrintErrors();
        return 1;
    }

    tinytensor::Interpreter interpreter(error_handler);
    interpreter.Interpret(statements);

    if (error_handler.HasErrors()) {
        std::cout << "{\"error\": \"Runtime Error\", \"details\": \"Check standard error stream\"}\n";
        error_handler.PrintErrors();
        return 1;
    }

    // JSON Output
    std::cout << "{\n\"tokens\": [\n";
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i].type != tinytensor::TokenType::END_OF_FILE) {
            std::cout << "  \"" << EscapeJSON(tokens[i].ToString()) << "\"";
            if (i < tokens.size() - 2) std::cout << ","; // -2 because EOF is last
            std::cout << "\n";
        }
    }
    std::cout << "],\n\"ast\": [\n";
    tinytensor::AstPrinter printer;
    for (size_t i = 0; i < statements.size(); ++i) {
        if (statements[i]) {
            std::cout << "  \"" << EscapeJSON(printer.Print(*statements[i])) << "\"";
            if (i < statements.size() - 1) std::cout << ",";
            std::cout << "\n";
        }
    }
    std::cout << "],\n\"sema\": {\n";
    
    const auto& symbols = analyzer.GetSymbolTable().GetSymbols();
    size_t sema_count = 0;
    for (const auto& [name, type] : symbols) {
        std::cout << "  \"" << EscapeJSON(name) << "\": \"" << EscapeJSON(tinytensor::ToString(type)) << "\"";
        if (++sema_count < symbols.size()) std::cout << ",\n"; else std::cout << "\n";
    }

    std::cout << "},\n\"env\": {\n";
    
    const auto& env = interpreter.GetEnvironment();
    size_t count = 0;
    for (const auto& [name, val] : env) {
        std::cout << "  \"" << EscapeJSON(name) << "\": {\n";
        std::cout << "    \"type\": \"" << (val.IsScalar() ? "Scalar" : "Tensor") << "\",\n";
        if (val.IsScalar()) {
            std::cout << "    \"value\": " << val.AsScalar() << "\n";
        } else {
            const auto& mat = val.AsMatrix();
            std::cout << "    \"value\": [";
            for(size_t r = 0; r < mat.size(); ++r) {
                std::cout << "[";
                for(size_t c = 0; c < mat[r].size(); ++c) {
                    std::cout << mat[r][c] << (c < mat[r].size() -1 ? ", " : "");
                }
                std::cout << "]" << (r < mat.size() -1 ? ", " : "");
            }
            std::cout << "]\n";
        }
        std::cout << "  }";
        if (++count < env.size()) std::cout << ",\n"; else std::cout << "\n";
    }
    std::cout << "}\n}\n";

    return 0;
}
