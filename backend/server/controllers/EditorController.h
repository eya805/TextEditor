#pragma once
#include <string>
namespace httplib {
struct Request;
struct Response;
} // namespace httplib
namespace EditorController {
void handle(const std::string &op, const httplib::Request &req, httplib::Response &res);
}
