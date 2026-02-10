#pragma once

#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>
#include <arpa/inet.h>
#include "myConnection.h"
#include "myParser.h"
#include "lateBinding.h"
#include "mySignal.h"
#include "../../libs/fileSystem/include/readFile.h"
#include "../../libs/fileSystem/include/writeFile.h"

class MyClient {
public:
    MyClient(const setting& stg);
    ~MyClient();

    void run();
private:
    bool request();
    bool receive();
    bool send();

    setting stg_;
    std::unique_ptr<MyConnection> connection_;
    std::unique_ptr<MyParser> parser_;
    std::unique_ptr<myFileSystem::ManagerFile> manager_;
    std::unique_ptr<LateBinding> binding_;
    std::unique_ptr<MySignal> signal_;
};