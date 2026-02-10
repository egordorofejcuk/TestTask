#include "../include/myConnection.h"
#include <iostream>

MyConnection::~MyConnection() {
    disconnect();
}

void MyConnection::connectToServer(const std::string& ip, unsigned short port) {
    sokcetDescriptor_ = socket(AF_INET, SOCK_STREAM, 0);
    if (sokcetDescriptor_ < 0) {
        throw std::invalid_argument("Uncurrect socket descriptor");
    }
    sockaddr_in adress;
    adress.sin_family = AF_INET;
    adress.sin_port = htons(port);
    adress.sin_addr.s_addr = INADDR_ANY;
    if (inet_pton(AF_INET, ip.c_str(), &adress.sin_addr) <= 0) {
        disconnect();
        throw std::invalid_argument("Invalid IP address");
    }
    if (connect(sokcetDescriptor_, (sockaddr*)&adress, sizeof(adress)) < 0) {
        disconnect();
        throw std::runtime_error("Connection error");
    }
    std::cout << "Connected" << std::endl;
}

void MyConnection::disconnect() {
    if (sokcetDescriptor_ >= 0) {
        close(sokcetDescriptor_);
        sokcetDescriptor_ = -1;
    }
}