#include "../include/myParser.h"
#include <iostream>

setting MyParser::getParser(int argc, char* argv[]) {
    setting stg;
    short find = 0;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (i + 1 < argc) {
            std::string value = argv[i + 1];
            if (arg == "-p" && isValid(value, "j")) {
                stg.port = std::stoi(value);
            } else if (arg =="-dst") {
                auto ind = value.find(":");
                if (ind == std::string::npos) {
                    stg.where = value;
                    stg.status = true;
                } else {
                    stg.ip = value.substr(0, ind);
                    stg.where = value.substr(ind + 1);
                    find++;
                    stg.status = false;
                }
            } else if (arg == "-src") {
                auto ind = value.find(':');
                if (ind != std::string::npos) {
                    stg.ip = value.substr(0, ind);
                    stg.from = value.substr(ind + 1);
                    find++;
                } else if (ind) {
                    stg.from = value;
                }
            } else if (arg == "-chunk") {
                if (isValid(value, "j")) {
                    stg.chunk = std::stoi(value);
                } else {
                    throw std::invalid_argument("Uncurrect data(chunk)");
                }
            } else {
                throw std::invalid_argument("Uncurrect data");
            }
            ++i;
        }
    }
    if (!isValid(stg.from, "path") || !isValid(stg.where, "path") || !isValid(stg.ip, "ip") || find != 1) {
        throw std::invalid_argument("Uncurrect data");
    }
    return stg;
}

bool MyParser::isValid(const std::string &str, const std::string &name) {
    bool res;
    if (name == "j") {
        return !str.empty() && std::all_of(str.begin(), str.end(), ::isdigit);
    } else if (name == "ip"){
        std::regex ip(
            "^(25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9][0-9]|[0-9])\\."
            "(25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9][0-9]|[0-9])\\."
            "(25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9][0-9]|[0-9])\\."
            "(25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9][0-9]|[0-9])$"
        );
        return !str.empty() && std::regex_match(str, ip);
    } else if (name == "path") {
        std::regex path(
            "^(\/|\.\/|\.\.\/)?[a-zA-Z0-9_. -]+(\/[a-zA-Z0-9_. -]+)*$"
        );
        return !str.empty() && std::regex_match(str, path);
    } else {
        return false;
    }
}