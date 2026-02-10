#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdio>
#include <filesystem>


class ManagerFile {
public:
    ManagerFile() = default ;
    virtual ~ManagerFile() = default;

    virtual bool open(const std::string &name) = 0;
    virtual bool close(bool res);
    unsigned int getSize(const std::string &name);
protected:
    std::string name_;
    std::string copy_;
    unsigned long long size_;
};
