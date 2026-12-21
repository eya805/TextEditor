#include "controllers/EditorController.h"
#include "httplib.h"
void registerRoutes(httplib::Server &server) {
    auto handler = [](std::string op) {
        return [op](const httplib::Request &req, httplib::Response &res) {
            EditorController::handle(op, req, res);
        };
    };
    for (std::string op : {"health", "text", "stats", "frequency", "files"})
        server.Get("/api/" + op, handler(op));
    for (std::string op :
         {"new", "insert", "delete", "undo", "redo", "search", "replace", "save", "open"})
        server.Post("/api/" + op, handler(op));
}
