#pragma once

#include <iostream>
#include <dlfcn.h>
#include "../../libs/screenPrinter/include/screenPrinter.h"

class LateBinding {
public:
    LateBinding(const std::string& name);
    ~LateBinding();
    void update(unsigned int now, unsigned int all);
private:
    void *ptr_ = nullptr;
    typedef void(*Print)(unsigned int, unsigned int);
    Print func_ = nullptr;
};