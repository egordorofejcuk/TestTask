#include "../include/writeFile.h"

namespace myFileSystem
{

    bool WriteFile::open(const std::string &name) {
        name_ = name;
        copy_ = name + ".tmp";
        output_.open(copy_, std::ios::binary);
        return output_.is_open();
    }

    bool WriteFile::write(const char* data, unsigned int size) {
        if (!data || size == 0) {
            return true;
        }
        if (output_.is_open()) {
            output_.write(data, size);
            return output_.good();
        }
        return false;
    }

    bool WriteFile::close(bool res) {
        if (output_.is_open()) {
            output_.close();
        }
        return ManagerFile::close(res);
    }
}
