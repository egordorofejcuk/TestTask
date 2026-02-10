#include "../include/myClient.h"

MyClient::MyClient(const setting &stg) 
    : stg_(stg), 
    connection_(std::make_unique<MyConnection>()), 
    binding_(std::make_unique<LateBinding>(TOSTRING(LIB_PATH))),
    manager_(nullptr),
    signal_(std::make_unique<MySignal>()) {
        signal_->setUp();
}

void MyClient::run() {
    if (!stg_.status) {
        manager_ = std::make_unique<ReadFile>();
        if (!manager_->open(stg_.from)) {
             throw std::runtime_error("Invalid file name: " + stg_.from);
        }
    }
    connection_->connectToServer(stg_.ip, stg_.port);
    request();
    bool res;
    if (stg_.status) {
        getFile();
    } else {
        giveFile();
    }
}

void MyClient::request() {
    unsigned int status = stg_.status ? 1 : 0;
    unsigned int statusSize = htonl(status);
    connection_->sendAll(&statusSize, sizeof(statusSize));
    if (stg_.status) {
        unsigned int nameSize = stg_.from.size();
        unsigned int netNameSize = htonl(nameSize);
        connection_->sendAll(&netNameSize, sizeof(netNameSize));
        connection_->sendAll(stg_.from.data(), nameSize);
    } else {
        unsigned int nameSize = stg_.where.size();
        unsigned int netNameSize = htonl(nameSize);
        connection_->sendAll(&netNameSize, sizeof(netNameSize));
        connection_->sendAll(stg_.where.data(), nameSize);
    }
    unsigned int chunkSize = htonl(stg_.chunk);
    connection_->sendAll(&chunkSize, sizeof(chunkSize));
}

void MyClient::getFile() {
    unsigned int netSize = 0;
    manager_ = std::make_unique<WriteFile>();
    signal_->setManager(manager_.get());
    connection_->recvAll(&netSize, sizeof(netSize));
    unsigned int size = ntohl(netSize);
    if (size == 0) {
        throw std::runtime_error("Server send empty file");
    }
    if (!manager_->open(stg_.where)) {
        throw std::runtime_error("Invalid file name: " + stg_.from);
    }
    std::vector<char> buf(stg_.chunk);
    unsigned int recorded = 0;
    while (recorded < size)
    {
        unsigned int toRead = std::min(stg_.chunk, size - recorded);
        connection_->recvAll(buf.data(), toRead);
        static_cast<WriteFile*>(manager_.get())->write(buf.data(), toRead);
        recorded += toRead;
        binding_->update(recorded, size);
    }
    std::cout << std::endl;
    bool res = (recorded == size);
    manager_->close(res);
}

void MyClient::giveFile() {
    manager_ = std::make_unique<ReadFile>();
    signal_->setManager(manager_.get());
    if (!manager_->open(stg_.from)) {
        throw std::runtime_error("Invalid file name: " + stg_.from);
    }
    unsigned int size = manager_->getSize(stg_.from);
    unsigned int fileSize = htonl(size);
    connection_->sendAll(&fileSize, sizeof(fileSize));
    unsigned int sending = 0;
    while (sending < size) 
    {
        std::vector<char> buf = static_cast<ReadFile*>(manager_.get())->read(stg_.chunk);
        if (buf.empty()) {
            break;
        }
        connection_->sendAll(buf.data(), buf.size());
        sending += buf.size();
        binding_->update(sending, size);
    }
    std::cout << std::endl;
}