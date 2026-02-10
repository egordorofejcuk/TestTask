#include "../include/writeFile.h"

bool WriteFile::open(const std::string &name) {
    name_ = name;
    copy_ = name + ".tmp";
    output_.open(copy_, std::ios::binary);
    return output_.is_open();
}

void WriteFile::write(const char *data, unsigned int size) {
    if (!data || size == 0)
    {
        throw std::invalid_argument("Uncurrect data");
    }
    if (output_.is_open())
    {
        output_.write(data, size);
        if (!output_.good()) {
            throw std::runtime_error("Data not written to file");
        }
        return;
    }
    throw std::runtime_error("Data not written to file");
}

bool WriteFile::close(bool res) {
    if (output_.is_open())
    {
        output_.close();
    }
    return ManagerFile::close(res);
}
