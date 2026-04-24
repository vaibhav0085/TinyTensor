#include "ErrorHandler.h"
#include <iostream>

namespace tinytensor {

void ErrorHandler::ReportError(const std::string& message, const Location& loc, std::string_view line_snippet) {
    errors_.push_back({message, loc, std::string(line_snippet)});
}

bool ErrorHandler::HasErrors() const {
    return !errors_.empty();
}

void ErrorHandler::PrintErrors() const {
    for (const auto& err : errors_) {
        std::cerr << "Error: " << err.message << " at line " 
                  << err.location.line << ", column " << err.location.column << "\n";
        
        // Print the snippet
        std::cerr << "  |\n";
        std::cerr << err.location.line << " | " << err.line_snippet << "\n";
        std::cerr << "  | ";
        
        // Print the pointer to the exact column
        // We use column - 1 because columns are 1-indexed, and we optionally need to account for the width of the line number block
        size_t pad_length = std::to_string(err.location.line).length() + 3; // "line | " is num digits + 3 (" | ")
        for (size_t i = 1; i < err.location.column; ++i) {
            std::cerr << " ";
        }
        std::cerr << "^\n\n";
    }
}

} // namespace tinytensor
