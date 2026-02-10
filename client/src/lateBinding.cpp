#include "../include/lateBinding.h"

LateBinding::LateBinding(const std::string& name) {
    std::cout << "name: " << name << std::endl;
    ptr_ = dlopen(name.c_str(), RTLD_LAZY);
    if (!ptr_) {
        return;
    }
    func_ = reinterpret_cast<Print>(dlsym(ptr_, "printOnScreen"));
    if (!func_) {
        dlclose(ptr_);
        ptr_ = nullptr;
        return;
    } else {
    }
    
}

LateBinding::~LateBinding() {
    if (ptr_) {
        dlclose(ptr_);
    }
}

void LateBinding::update(unsigned int now, unsigned int all) {
    if (func_) {
        func_(now, all);
    }
}