#pragma once

#include <string>
#include <string_view>
#include <vector>
#include "../lexer/Token.h"

namespace tinytensor {

struct Error {
    std::string message;
    Location location;
    std::string line_snippet; // Copy of the line so string_view remains valid even if source buffer dies
};

class ErrorHandler {
public:
    void ReportError(const std::string& message, const Location& loc, std::string_view line_snippet);
    bool HasErrors() const;
    void PrintErrors() const;

private:
    std::vector<Error> errors_;
};

} // namespace tinytensor
