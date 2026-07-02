#include "demo_utils.h"
#include <iostream>
#include <string>

namespace structural::adapter {

// 第三方库接口（无法修改）
class LegacyPrinter {
public:
    void printOldFormat(const std::string& text) {
        std::cout << "Legacy: " << text << '\n';
    }
};

// 客户端期望的接口
class Printer {
public:
    virtual ~Printer() = default;
    virtual void print(const std::string& text) = 0;
};

class PrinterAdapter : public Printer {
public:
    explicit PrinterAdapter(LegacyPrinter& legacy) : legacy_(legacy) {}

    void print(const std::string& text) override {
        legacy_.printOldFormat(text);
    }

private:
    LegacyPrinter& legacy_;
};

void run() {
    demo::section("Adapter");
    LegacyPrinter legacy;
    PrinterAdapter adapter(legacy);
    adapter.print("Hello via adapter");
}

}  // namespace structural::adapter
