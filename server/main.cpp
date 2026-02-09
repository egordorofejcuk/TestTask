#include <iostream>
#include "include/server.h"

int main(int argc, char* argv[]) {
    std::cout << "port: " << argv[argc - 1] << std::endl; 
    MyServer server(std::stoi(argv[argc - 1]));
    server.start();
}