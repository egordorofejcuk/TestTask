#include "../include/readFile.h"

namespace myFileSystem {

    bool ReadFile::open(const std::string &name) {
        name_ = name;
        input_.open(name, std::ios::binary);
        return input_.is_open();
    }

    std::vector<char> ReadFile::read(unsigned int n) {
        std::vector<char> buf(n);
        if (input_.is_open()) {
            input_.read(buf.data(), n);
            std::streamsize realSize = input_.gcount();
            if (realSize < n) {
                buf.resize(realSize);
            }
        } else {
            buf.clear();
        }
        return buf;
    }

    bool ReadFile::close(bool res) {
        if (input_.is_open()) {
            input_.close();
        }
        return ManagerFile::close(res);
    }
}