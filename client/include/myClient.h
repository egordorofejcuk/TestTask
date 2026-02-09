#pragma once

#include <vector>
#include <iostream>
#include <algorithm>
#include <arpa/inet.h>
#include "myConnection.h"
#include "myParser.h"
#include "lateBinding.h"
#include "../../libs/fileSystem/include/readFile.h"
#include "../../libs/fileSystem/include/writeFile.h"

class MyClient {
public:
    MyClient(const setting& stg);

    void run();
private:
    bool request();
    bool receive();

    setting stg_;
    MyConnection *connection_;
    MyParser *parser_;
    myFileSystem::ManagerFile *manager_;
    LateBinding *binding_;
};