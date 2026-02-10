#pragma once

#include "fileSystem.h"


class WriteFile : public ManagerFile {
public:
    WriteFile() = default;
    ~WriteFile() = default;

    bool open(const std::string &name) override; 
    void write(const char *data, unsigned int size);
    bool close(bool res) override;
private:
    std::ofstream output_;
};