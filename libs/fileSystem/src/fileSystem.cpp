#include "../include/fileSystem.h"

namespace myFileSystem {

    bool ManagerFile::openRead(const std::string &name) {
        name_ = name;
        input_.open(name, std::ios::binary);
        return input_.is_open();
    }

    bool ManagerFile::openWrite(const std::string &name) {
        name_ = name;
        copy_ = name + ".tmp";
        output_.open(copy_, std::ios::binary);
        return output_.is_open();
    }

    bool ManagerFile::close(bool res) {
        if (output_) output_.close();
        if (input_) input_.close();

        if (!copy_.empty()) { 
            if (res) {
                std::rename(copy_.c_str(), name_.c_str());
            } else {
                std::remove(copy_.c_str());
            }
            copy_.clear();
        }
        return true;
    }

    std::vector<char> ManagerFile::read(unsigned int n) {
        std::vector<char> buffer(n);
        if (input_.is_open()) {
            input_.read(buffer.data(), n);
            std::streamsize realSize = input_.gcount();
            if (realSize < n) {
                buffer.resize(realSize);
            }
        } else {
            buffer.clear();
        }
        return buffer;
    }

    bool ManagerFile::write(const char *data, unsigned int size) {
        if (!data || size == 0) {
            return true;
        }
        if (output_.is_open()) {
            output_.write(data, size);
            return output_.good();
        }
        return false;
    }

    unsigned int ManagerFile::getSize(const std::string &name) {
        if (std::filesystem::exists(name)) {
            return std::filesystem::file_size(name);
        }
        return 0;
    }
}