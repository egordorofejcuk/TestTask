#pragma once

#include <signal.h>
#include "../../libs/fileSystem/include/fileSystem.h"

class MySignal {
public:
    static MySignal* signal_; 
    MySignal();
    ~MySignal();

    void setManager(myFileSystem::ManagerFile *manager);
    void setUp();
    static void currectClose(int signum);

private:
    myFileSystem::ManagerFile *manager_;
};