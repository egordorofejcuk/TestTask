#pragma once

#include "fileSystem.h"

namespace myFileSystem {

class ReadFile : public ManagerFile {
public:
    ReadFile() = default;
    ~ReadFile() = default;

    bool open(const std::string &name) override;
    std::vector<char> read(unsigned int n);
    bool close(bool res) override;
private:
    std::ifstream input_;
};
}