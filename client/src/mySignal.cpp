#include "../include/mySignal.h"

MySignal* MySignal::signal_ = nullptr;

MySignal::MySignal() : manager_(nullptr) {
    signal_ = this;
};

MySignal::~MySignal() {
    signal_ = nullptr;
}

void MySignal::setManager(myFileSystem::ManagerFile *manager) {
    manager_ = manager;
}

void MySignal::setUp() {
    struct sigaction sig;
    sig.sa_handler = MySignal::currectClose;
    sigemptyset(&sig.sa_mask);
    sig.sa_flags = 0;
    sigaction(SIGINT, &sig, nullptr);
    sigaction(SIGTERM, &sig, nullptr);
    signal(SIGPIPE, SIG_IGN);
}

void MySignal::currectClose(int signum) {
    if (signal_ && signal_->manager_ && (signum == SIGINT || signum == SIGTERM)) {
        signal_->manager_->close(false);
    }
}