#include "../include/myClient.h"

MyClient::MyClient(const setting &stg) 
    : stg_(stg), connection_(new MyConnection()), binding_(new LateBinding("./build/screenPrinter/screenPrinter.so")) {}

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
    if (!receive()) {
        return;
    }

}

bool MyClient::request() {
    unsigned int nameSize = stg_.from.size();
    unsigned int netNameSize = htonl(nameSize);
    unsigned int chunkSize = htonl(stg_.chunk);
    std::cout << "[C] Sending request (File: " << stg_.from << ", Chunk: " << stg_.chunk << ")" << std::endl;
    if (!connection_->sendAll(&netNameSize, sizeof(netNameSize))) {
        std::cout << 1 << std::endl;
        return false;
    }
    if (!connection_->sendAll(stg_.from.data(), nameSize)) {
        std::cout << 2 << std::endl;
        return false;
    }
    if (!connection_->sendAll(&chunkSize, sizeof(chunkSize))) {
        std::cout << 3 << std::endl;
        return false;
    }
    return true;
}

bool MyClient::receive() {
    unsigned int netSize = 0;
    manager_ = new myFileSystem::WriteFile();
    if (!connection_->recvAll(&netSize, sizeof(netSize))) {
        return false;
    }
    unsigned int size = htonl(netSize);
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
        static_cast<myFileSystem::WriteFile*>(manager_)->write(buf.data(), toRead);
        binding_->update(bytes, size);
        bytes += toRead;
        
    }
    manager_->close(true);
    std::cout << "\n[C] Downloaded " << bytes << " / " << size << " bytes" << std::endl;
    return bytes == size;
}