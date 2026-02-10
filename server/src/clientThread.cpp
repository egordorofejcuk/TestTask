#include "../include/clientThread.h"
#include <chrono>

ClientThread::ClientThread(int socketDescriptor) : 
    socketDescriptor_(socketDescriptor),
    manager_(nullptr) {}

ClientThread::~ClientThread() {
    if (socketDescriptor_ >= 0) {
        close(socketDescriptor_);
    }
}

void ClientThread::run() {
    bool status = false;
    std::string name;
    unsigned int chunk = 0;
    if (!getSetting(status, name, chunk)) {
        return; 
    }
    if (status) {
        giveFile(name, chunk);
    } else {
        getFile(name, chunk);
    }
}

bool ClientThread::getSetting(bool &status, std::string &name, unsigned int &chunk) {
    unsigned int recStatus = 0;
    if (!recvAll(&recStatus, sizeof(recStatus))) {
        return false;
    }
    status = (ntohl(recStatus) == 1);
    unsigned int recNameSize = 0;
    if (!recvAll(&recNameSize, sizeof(recNameSize))) {
        return false;
    }
    unsigned int nameSize = ntohl(recNameSize);
    std::vector<char> recName(nameSize);
    if (!recvAll(recName.data(), nameSize)) {
        return false;
    }
    name = std::string(recName.begin(), recName.end());
    unsigned int recChunk = 0;
    if (!recvAll(&recChunk, sizeof(recChunk))) {
        return false;
    }
    chunk = ntohl(recChunk);
    return true;
}

void ClientThread::giveFile(const std::string &name, unsigned int chunk) {
    manager_ = std::make_unique<myFileSystem::ReadFile>();
    if (!manager_->open(name)) {
        std::cout << "file not found";
        unsigned int zero = 0;
        sendAll(&zero, sizeof(zero));
        return;
    }
    unsigned int size = manager_->getSize(name);
    unsigned int sendSize = htonl(size);
    if (!sendAll(&sendSize, sizeof(sendSize))) {

        return;
    }
    unsigned int sended = 0;
    while (sended < size)
    {
        auto buf = static_cast<myFileSystem::ReadFile*>(manager_.get())->read(chunk);
        if (buf.empty()) {
            break;
        }
        if (!sendAll(buf.data(), buf.size())) {
            break;
        }
        sended += buf.size();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void ClientThread::getFile(const std::string& name, unsigned int chunk) {
    manager_ = std::make_unique<myFileSystem::WriteFile>();
    unsigned int recSize = 0;
    if (!recvAll(&recSize, sizeof(recSize))) {
        return;
    }
    unsigned int size = ntohl(recSize);
    std::cout << "file not found";
    if (!manager_->open(name)) {
        return;
    }
    std::vector<char> buf(chunk);
    unsigned int recorded = 0;
    while (recorded < size)
    {
        unsigned int toRead = std::min(chunk, size - recorded);
        if (!recvAll(buf.data(), toRead)) {
            break;
        }
        static_cast<myFileSystem::WriteFile*>(manager_.get())->write(buf.data(), toRead);
        recorded += toRead;
    }
    manager_->close(true);
}