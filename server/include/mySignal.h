#pragma once

#include <signal.h>

class MyServer;

class MySignal {
public:
    static MySignal* signal_; 
    MySignal();
    ~MySignal();

    void setServer(MyServer *server);
    void setUp();
    static void currectClose(int signum);

private:
    MyServer *server_;
};