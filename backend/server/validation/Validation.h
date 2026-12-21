#pragma once
#include "json.hpp"
#include <string>
struct ApiError {
    int status;
    std::string code, message;
};
using Json = nlohmann::json;
constexpr size_t maxBytes = 1024 * 1024;
namespace Validation {
bool filename(const std::string &name);
void check(const std::string &op, const Json &body);
} // namespace Validation
