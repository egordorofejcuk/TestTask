#pragma once

#include <signal.h>
#include "../../libs/fileSystem/include/fileSystem.h"

class MySignal {
public:
    static MySignal* signal_; 
    MySignal();
    ~MySignal();

    void setManager(ManagerFile *manager);
    void setUp();
    static void currectClose(int signum);

private:
    ManagerFile *manager_;
};