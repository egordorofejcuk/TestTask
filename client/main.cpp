#include <iostream>
#include "include/myClient.h"
#include "include/myParser.h"

int main(int argc, char* argv[]) {
    setting stg = MyParser::getParser(argc, argv);
    if (!stg.valid) {
        std::cout << "uncorrect";
        return 1;
    }
    MyClient client(stg);
    client.run();
}