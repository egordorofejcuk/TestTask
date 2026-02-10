#include <iostream>
#include "include/myClient.h"
#include "include/myParser.h"

int main(int argc, char* argv[]) {
    try{
        setting stg = MyParser::getParser(argc, argv);
        MyClient client(stg);
        client.run();
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}