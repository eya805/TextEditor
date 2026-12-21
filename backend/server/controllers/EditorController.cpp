#include "EditorController.h"
#include "../services/EditorService.h"
#include "httplib.h"
void EditorController::handle(const std::string &op, const httplib::Request &req,
                              httplib::Response &res) {
    static EditorService editor;
    auto fail = [&](ApiError error) {
        res.status = error.status;
        Json response = {{"success", false}, {"error", error.code}, {"message", error.message}};
        res.set_content(response.dump(), "application/json");
    };
    try {
        Json body = Json::object();
        if (req.method == "POST") {
            auto type = req.get_header_value("Content-Type");
            if (type.substr(0, type.find(';')) != "application/json")
                throw ApiError{400, "INVALID_INPUT", "Expected application/json"};
            body = Json::parse(req.body, nullptr, false);
        } else if (!req.body.empty())
            throw ApiError{400, "INVALID_INPUT", "Unexpected body"};
        Validation::check(op, body);
        res.set_content(editor.run(op, body).dump(), "application/json");
    } catch (const ApiError &e) {
        fail(e);
    } catch (const std::out_of_range &) {
        fail({400, "INVALID_POSITION", "Invalid UTF-16 range"});
    } catch (const std::invalid_argument &) {
        fail({400, "INVALID_INPUT", "Invalid UTF-8"});
    } catch (...) {
        fail({500, "INTERNAL_ERROR", "Operation failed"});
    }
}
