#include <iostream>
#include <string>
#include "include/myServer.h"

int main(int argc, char* argv[]) {
    int port = 8080;
    try {
        if (argc == 3 && std::string(argv[1]) == "-p") {
            size_t size;
            std::string strPort = std::string(argv[2]);
            port = std::stoi(strPort, &size);
            if (size < strPort.size() || port < 1 || port > 65535) {
                throw std::runtime_error("Invalid port");
            }
        } else if (argc != 1) {
            throw std::runtime_error("Invalid port");
        }
        MyServer server(port);
        server.start();
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}