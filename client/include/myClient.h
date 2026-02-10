#pragma once

#define STRINGIFY(x) #x
#define TOSTRING(x) STRINGIFY(x)

#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>
#include <arpa/inet.h>
#include <stdexcept>
#include "myConnection.h"
#include "myParser.h"
#include "lateBinding.h"
#include "mySignal.h"
#include "../../libs/fileSystem/include/readFile.h"
#include "../../libs/fileSystem/include/writeFile.h"

class MyClient {
public:
    MyClient(const setting& stg);

    void run();
private:
    void request();
    void getFile();
    void giveFile();

    setting stg_;
    std::unique_ptr<MyConnection> connection_;
    std::unique_ptr<MyParser> parser_;
    std::unique_ptr<ManagerFile> manager_;
    std::unique_ptr<LateBinding> binding_;
    std::unique_ptr<MySignal> signal_;
};