#include "../include/fileSystem.h"

namespace myFileSystem {

    bool ManagerFile::close(bool res) {
        if (!copy_.empty()) { 
            if (res) {
                std::rename(copy_.c_str(), name_.c_str());
            } else {
                std::cout << "remove" << std::endl;
                std::remove(copy_.c_str());
            }
            copy_.clear();
        }
        return true;
    }

    unsigned int ManagerFile::getSize(const std::string &name) {
        if (std::filesystem::exists(name)) {
            return std::filesystem::file_size(name);
        }
        return 0;
    }
}