#include "../include/myConnection.h"
#include <iostream>

MyConnection::~MyConnection() {
    disconnect();
}

bool MyConnection::connectToServer(const std::string& ip, unsigned short port) {
    sokcetDescriptor_ = socket(AF_INET, SOCK_STREAM, 0);
    //std::cout << sokcetDescriptor_ << std::endl;
    if (sokcetDescriptor_ < 0) {
        //std::cout << "error connection str 11" << std::endl;
        return false;
    }
    sockaddr_in adress;
    adress.sin_family = AF_INET;
    adress.sin_port = htons(port);
    adress.sin_addr.s_addr = INADDR_ANY;
    if (inet_pton(AF_INET, ip.c_str(), &adress.sin_addr) <= 0) {
        //std::cout << "error connection str 18" << std::endl;
        disconnect();
        return false;
    }
    if (connect(sokcetDescriptor_, (sockaddr*)&adress, sizeof(adress)) < 0) {
        //std::cout << "error connection str 22" << std::endl;
        disconnect();
        return false;
    }
    //std::cout << "connected" << std::endl;
    return true;
}

void MyConnection::disconnect() {
    if (sokcetDescriptor_ >= 0) {
        close(sokcetDescriptor_);
        sokcetDescriptor_ = -1;
    }
}