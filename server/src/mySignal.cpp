#include "../include/mySignal.h"
#include "../include/myServer.h"

MySignal* MySignal::signal_ = nullptr;

MySignal::MySignal() : server_(nullptr) {
    signal_ = this;
};

MySignal::~MySignal() {
    signal_ = nullptr;
}

void MySignal::setServer(MyServer *server) {
    server_ = server;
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
    if (signal_ && signal_->server_ && (signum == SIGINT || signum == SIGTERM)) {
        signal_->server_->exit();
    }
}