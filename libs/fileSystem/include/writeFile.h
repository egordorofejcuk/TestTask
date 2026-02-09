#pragma once

#include "fileSystem.h"

namespace myFileSystem {

class WriteFile : public ManagerFile {
public:
    WriteFile() = default;
    ~WriteFile() = default;

    bool open(const std::string &name) override; 
    bool write(const char *data, unsigned int size);
    bool close(bool res) override;
private:
    std::ofstream output_;
};
}