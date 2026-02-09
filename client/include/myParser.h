#pragma once

#include <sstream>
#include <typeinfo>
#include <algorithm>
#include <regex>
#include "setting.h"

class MyParser {
public:
    static setting getParser(int argc, char* argv[]);
private:
    static bool isValid(const std::string& str, const std::string& type);
};