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
    std::cout << "[S] Waiting for request..." << std::endl;
    std::string name;
    manager_ = new myFileSystem::ReadFile();
    unsigned int size = 0;
    if (!request(name, size)) {
        return; 
    }
    std::cout << "[S] Client wants: " << name << " (chunk: " << size << ")" << std::endl;
    if (!manager_->open(name)) {
        std::cerr << "[S] File not found: " << name << std::endl;
        sendSize(0);
        return;
    }

    unsigned int totalSize = manager_->getSize(name);
    if (!sendSize(totalSize)) {
        return;
    }
    unsigned int sending = 0;
    std::cout << "[S] total size: " <<  totalSize << std::endl;
    while (sending < totalSize)
    {
        std::vector<char> buf = static_cast<myFileSystem::ReadFile*>(manager_)->read(size);
        if (buf.empty()) {
            break;
        }
        if (!sendAll(buf.data(), buf.size())) {
            std::cerr << "[S] Send error at " << sending << std::endl;
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        sending += buf.size();
        std::cout << "[S] Done. Sent " << sending << " bytes." << std::endl;
    }
    manager_->close(true);    
}

bool ClientThread::request(std::string &name, unsigned int &size) {
    unsigned int first;
    unsigned int last;
    if (!recvAll(&first, sizeof(first))) {
        return false;
    }
    first = ntohl(first);
    std::vector<char> buf(first);
    if (!recvAll(buf.data(), first)) {
        return false;
    }
    name = std::string(buf.begin(), buf.end());
    if (recv(socketDescriptor_, &last, sizeof(last), 0) <= 0) {
        return false;
    }
    size = ntohl(last);
    std::cout << "[REQ] NameLen: " << first << ", ChunkSize: " << size << std::endl;
    return true;
}

bool ClientThread::sendSize(unsigned int size) {
    size = htonl(size);
    return sendAll(&size, sizeof(size));
}
