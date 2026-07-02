#include "demo_utils.h"
#include <iostream>
#include <string>

namespace structural::facade {

class CPU {
public:
    void freeze() { std::cout << "CPU freeze\n"; }
    void jump(long addr) { std::cout << "CPU jump to " << addr << '\n'; }
    void execute() { std::cout << "CPU execute\n"; }
};

class Memory {
public:
    void load(long addr, const std::string& data) {
        std::cout << "Memory load at " << addr << ": " << data << '\n';
    }
};

class ComputerFacade {
public:
    void start() {
        cpu_.freeze();
        memory_.load(0, "bootloader");
        cpu_.jump(0);
        cpu_.execute();
    }

private:
    CPU cpu_;
    Memory memory_;
};

void run() {
    demo::section("Facade");
    ComputerFacade computer;
    computer.start();
}

}  // namespace structural::facade
