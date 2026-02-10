#include "../include/myServer.h"

MyServer::MyServer(unsigned short port) : port_(port), signal_(std::make_unique<MySignal>()) {
    serverDescriptor_ = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in adress {};
    adress.sin_family = AF_INET;
    adress.sin_port = htons(port_);
    adress.sin_addr.s_addr = INADDR_ANY;
    bind(serverDescriptor_, (sockaddr*)&adress, sizeof(adress));
    listen(serverDescriptor_, 128);
}

MyServer::~MyServer() {
    exit();
}

void MyServer::start() {
    signal_->setServer(this);
    signal_->setUp();
    is_start = true;
    std::cout << "start server" << std::endl;
    while (is_start)
    {
        sockaddr_in adress;
        socklen_t size = sizeof(adress);
        int client = accept(serverDescriptor_, (sockaddr*)&adress, &size);
        if (client >= 0) {
            incomingConnection(client);
            std::lock_guard<std::mutex> lock(mtx_);
            threads_.emplace_back([this, client]() {
                try {
                    ClientThread ct(client);
                    ct.run();
                } catch (const std::exception& e) {
                    std::cerr << "Error: " << e.what() << std::endl;
                }
                this->disconected(client);
            });
        }
    }
}

void MyServer::exit() {
    if (!is_start && threads_.empty()) {
        return;
    }
    is_start = false;
    shutdown(serverDescriptor_, SHUT_RD);
    close(serverDescriptor_);
    {
    std::lock_guard<std::mutex> lock(mtx_);
    for (auto i : clients_) {
        shutdown(i, SHUT_RDWR);
        close(i);
    }
    clients_.clear();
    }
    for (auto& t : threads_) {
        if (t.joinable()) {
            t.join();
        }
    }
    threads_.clear();     
}

void MyServer::incomingConnection(unsigned int socketDescriptor) {
    std::cout << "new connection: " << socketDescriptor << std::endl;
    std::lock_guard<std::mutex> lock(mtx_);
    clients_.push_back(socketDescriptor);
}

void MyServer::disconected(unsigned int socketDescriptor) {
    std::cout << "disckonected:  " << socketDescriptor << std::endl;
    std::lock_guard<std::mutex> lock(mtx_);
    for (auto iterator = clients_.begin(); iterator != clients_.end(); ++iterator) {
        if (*iterator == socketDescriptor) {
            clients_.erase(iterator);
            break;
        }
    }
}