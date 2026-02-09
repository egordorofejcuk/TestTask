#include "../include/screenPrinter.h"

extern "C" {
    void printOnScreen(unsigned int valid, unsigned int real) {
        if (real <= 0) {
            return;
        }
        double precents = (static_cast<double>(valid) / real) * 100;
        std::cerr << "\r" << valid << "/" << real << " (" << precents << "%)" << std::flush;
    }
}