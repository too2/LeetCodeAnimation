#pragma once
#include <iostream>
#include <string>

namespace demo {

inline void section(const std::string& title) {
    std::cout << "\n========== " << title << " ==========\n";
}

}  // namespace demo
