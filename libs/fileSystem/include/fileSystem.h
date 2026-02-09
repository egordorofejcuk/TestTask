#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdio>
#include <filesystem>

namespace myFileSystem {

class ManagerFile {
public:
    ManagerFile() = default ;
    ~ManagerFile() = default;

    virtual bool open(const std::string &name) = 0;
    //bool openRead(const std::string& name);
    std::vector<char> read(unsigned int n);
    bool write(const char *data, unsigned int size);
    bool close(bool res);
    unsigned int getSize(const std::string &name);
protected:
    //std::ifstream input_;
    //std::ofstream output_;
    std::string name_;
    std::string copy_;
    unsigned long long size_;
};
}