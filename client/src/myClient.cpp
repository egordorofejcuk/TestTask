#include "../include/myClient.h"

MyClient::MyClient(const setting &stg) 
    : stg_(stg), 
    connection_(std::make_unique<MyConnection>()), 
    binding_(std::make_unique<LateBinding>("./build/screenPrinter/screenPrinter.so")),
    manager_(nullptr) {}

void MyClient::run() {
    if (!stg_.valid) {
        return;
    }
    if (!connection_->connectToServer(stg_.ip, stg_.port)) {
        return;
    }
    if (!request()) {
        return;
    }
    bool res;
    if (stg_.status) {
        res = receive();
    } else {
        res = send();
    }
    

}

bool MyClient::request() {
    unsigned int status = stg_.status ? 1 : 0;
    unsigned int statusSize = htonl(status);
    if (!connection_->sendAll(&statusSize, sizeof(statusSize))) {
        return false;   
    }
    unsigned int nameSize = stg_.from.size();
    unsigned int netNameSize = htonl(nameSize);
    if (!connection_->sendAll(&netNameSize, sizeof(netNameSize))) {
        std::cout << 1 << std::endl;
        return false;
    }
    if (!connection_->sendAll(stg_.from.data(), nameSize)) {
        std::cout << 2 << std::endl;
        return false;
    }
    unsigned int chunkSize = htonl(stg_.chunk);
    if (!connection_->sendAll(&chunkSize, sizeof(chunkSize))) {
        std::cout << 3 << std::endl;
        return false;
    }
    return true;
}

bool MyClient::receive() {
    unsigned int netSize = 0;
    manager_ = std::make_unique<myFileSystem::WriteFile>();
    if (!connection_->recvAll(&netSize, sizeof(netSize))) {
        return false;
    }
    unsigned int size = ntohl(netSize);
    if (size == 0) {
        return false;
    }
    std::cout << "[C] Expecting " << size << " bytes" << std::endl;
    if (!manager_->open(stg_.where)) {
        return false;
    }
    std::vector<char> buf(stg_.chunk);
    unsigned int bytes = 0;
    while (bytes < size)
    {
        unsigned int toRead = std::min(stg_.chunk, size - bytes);
        if (!connection_->recvAll(buf.data(), toRead)) {
            break;
        }
        static_cast<myFileSystem::WriteFile*>(manager_.get())->write(buf.data(), toRead);
        bytes += toRead;
        binding_->update(bytes, size);
        
    }
    std::cout << "completed" << std::endl;
    manager_->close(true);
    std::cout << "\n[C] Downloaded " << bytes << " / " << size << " bytes" << std::endl;
    return bytes == size;
}

bool MyClient::send() {
    std::cout << "sending" << std::endl;
    manager_ = std::make_unique<myFileSystem::ReadFile>();
    if (!manager_->open(stg_.from)) {
        return false;
    }
    unsigned int size = manager_->getSize(stg_.from);
    unsigned int fileSize = htonl(size);
    if (!connection_->sendAll(&fileSize, sizeof(fileSize))) {
        return false;
    }
    unsigned int sending = 0;
    while (sending < size) 
    {
        std::vector<char> buf = static_cast<myFileSystem::ReadFile*>(manager_.get())->read(stg_.chunk);
        if (buf.empty()) {
            break;
        }
        if (!connection_->sendAll(buf.data(), buf.size())) {
            break;
        }
        sending += buf.size();
        binding_->update(sending, size);
    }
    return sending == size;
}