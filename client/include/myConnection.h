#pragma once

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <vector>
#include <string>
#include <stdexcept>

class MyConnection {
public:
    MyConnection() = default;
    ~MyConnection();
    MyConnection& operator=(const MyConnection&) = delete;
    MyConnection(const MyConnection&) = delete;

    void connectToServer(const std::string &ip, unsigned short port);
    void disconnect();
    template<typename T>
    void recvAll(T *buf, unsigned int size) {
        unsigned int locat = 0;
        auto ptr = reinterpret_cast<char*>(buf);
        while (locat < size) {
            auto bytes = recv(sokcetDescriptor_, ptr + locat, size - locat, 0);
            if (bytes <= 0) {
                throw std::runtime_error("Connection closed");
            }
            locat += bytes;
        }
    };
    template<typename T>
    void sendAll(const T *buf, unsigned int size) {
        unsigned int locat = 0;
        auto ptr = reinterpret_cast<const char*>(buf);
        while (locat < size) {
            auto bytes = send(sokcetDescriptor_, ptr + locat, size - locat, 0);
            if (bytes <= 0) {
                throw std::runtime_error("Connection closed");
            }
            locat += bytes;
        }
    }

private:
    int sokcetDescriptor_ = -1;
};