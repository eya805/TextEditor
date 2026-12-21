#include "httplib.h"
#include <iostream>
void registerRoutes(httplib::Server &);
int main(int argc, char **argv) {
    int port = argc == 2 ? std::stoi(argv[1]) : 8080;
    if (port < 1 || port > 65535)
        return 1;
    httplib::Server server;
    server.set_payload_max_length(8 * 1024 * 1024);
    registerRoutes(server);
    std::cout << "Starting on http://127.0.0.1:" << port << "\n";
    return server.listen("127.0.0.1", port) ? 0 : 1;
}
