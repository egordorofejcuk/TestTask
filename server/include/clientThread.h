#pragma once

#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <memory>
#include <string>
#include <thread>
#include <vector>
#include <unistd.h>
#include <endian.h>
#include <stdexcept>
#include <chrono>
#include "../../libs/fileSystem/include/readFile.h"
#include "../../libs/fileSystem/include/writeFile.h"

class ClientThread
{
public:
    ClientThread(int socketDescriptor);
    ~ClientThread();

    void run();

private:
    bool getSetting(bool &status, std::string &name, unsigned int &chunk);
    void getFile(const std::string &name, unsigned int chunk);
    void giveFile(const std::string &name, unsigned int chunk);

    template <typename T>
    void recvAll(T *buf, unsigned int size)
    {
        unsigned int locat = 0;
        auto ptr = reinterpret_cast<char*>(buf);
        while (locat < size)
        {
            auto bytes = recv(socketDescriptor_, ptr + locat, size - locat, 0);
            if (bytes <= 0)
            {
                throw std::runtime_error("Connection closed");
            }
            locat += bytes;
        }
    }
    template <typename T>
    void sendAll(const T* data, unsigned int size) {
        unsigned int locat = 0;
        auto ptr = reinterpret_cast<const char*>(data);
        while (locat < size)
        {
            auto bytes = send(socketDescriptor_, ptr + locat, size - locat, MSG_NOSIGNAL);
            if (bytes < 0) {
                throw std::runtime_error("Connection closed");
            }
            locat += bytes;
        }
    }

    int socketDescriptor_;
    std::unique_ptr<ManagerFile> manager_;
};