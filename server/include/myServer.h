#pragma once

#include <netinet/in.h>
#include <unistd.h>
#include <thread>
#include <mutex>
#include <memory>
#include <vector>
#include <atomic>
#include <list>
#include <stdexcept>
#include "clientThread.h"
#include "mySignal.h"

class MyServer {
public:
    explicit MyServer(unsigned short port = 8080);
    ~MyServer();

    void start();
    void exit();
private:
    void incomingConnection(unsigned int socketDescriptor);
    void disconected(unsigned int disconected);

    std::atomic_bool is_start = false;
    unsigned short port_;
    int serverDescriptor_;
    std::mutex mtx_;
    std::list<std::thread> threads_;
    std::vector<int> clients_;
    std::unique_ptr<MySignal> signal_;
};