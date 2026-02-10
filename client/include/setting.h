#pragma once

#include <string>

struct setting
{
    unsigned int port = 8080;
    std::string ip;
    std::string from;
    std::string where;
    unsigned int chunk = 1024;
    bool status;
};
