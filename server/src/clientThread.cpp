#include "../include/clientThread.h"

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
    recvAll(&recStatus, sizeof(recStatus));
    status = (ntohl(recStatus) == 1);
    unsigned int recNameSize = 0;
    recvAll(&recNameSize, sizeof(recNameSize));
    unsigned int nameSize = ntohl(recNameSize);
    std::vector<char> recName(nameSize);
    recvAll(recName.data(), nameSize);
    name = std::string(recName.begin(), recName.end());
    unsigned int recChunk = 0;
    recvAll(&recChunk, sizeof(recChunk));
    chunk = ntohl(recChunk);
    return true;
}

void ClientThread::giveFile(const std::string &name, unsigned int chunk) {
    manager_ = std::make_unique<ReadFile>();
    if (!manager_->open(name)) {
        unsigned int zero = 0;
        sendAll(&zero, sizeof(zero));
        throw std::invalid_argument("Invalid file name");
    }
    unsigned int size = manager_->getSize(name);
    unsigned int sendSize = htonl(size);
    sendAll(&sendSize, sizeof(sendSize));
    unsigned int sended = 0;
    while (sended < size)
    {
        auto buf = static_cast<ReadFile*>(manager_.get())->read(chunk);
        if (buf.empty()) {
            break;
        }
        sendAll(buf.data(), buf.size());
        sended += buf.size();
        //std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void ClientThread::getFile(const std::string& name, unsigned int chunk) {
    manager_ = std::make_unique<WriteFile>();
    unsigned int recSize = 0;
    recvAll(&recSize, sizeof(recSize));
    unsigned int size = ntohl(recSize);
    if (!manager_->open(name)) {
        throw std::invalid_argument("Invalid file name");
    }
    std::vector<char> buf(chunk);
    unsigned int recorded = 0;
    while (recorded < size)
    {
        unsigned int toRead = std::min(chunk, size - recorded);
        recvAll(buf.data(), toRead);
        static_cast<WriteFile*>(manager_.get())->write(buf.data(), toRead);
        recorded += toRead;
    }
    manager_->close(recorded == size);
}