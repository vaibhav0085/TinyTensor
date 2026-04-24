cmake_minimum_required(VERSION 3.10)
project(TinyTensor)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Error Handler
add_library(Error frontend/error/ErrorHandler.cpp)

# Lexer
add_library(Lexer frontend/lexer/Lexer.cpp frontend/lexer/Token.cpp)
target_link_libraries(Lexer PUBLIC Error)

# AST Utilities & Parser
add_library(Parser frontend/parser/Parser.cpp frontend/ast/AstPrinter.cpp)
target_link_libraries(Parser PUBLIC Lexer)

# Semantic Analyzer
add_library(Sema frontend/sema/SemanticAnalyzer.cpp)
target_link_libraries(Sema PUBLIC Parser)

# Interpreter
add_library(Interpreter backend/eval/Interpreter.cpp)
target_link_libraries(Interpreter PUBLIC Parser)

# Main executable test driver
add_executable(TinyTensor_Compiler main.cpp)
target_link_libraries(TinyTensor_Compiler PUBLIC Sema Interpreter)
target_link_options(TinyTensor_Compiler PRIVATE -static)
