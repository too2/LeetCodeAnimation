#include "demo_utils.h"
#include <memory>
#include <string>

namespace creational::singleton {

class Logger {
public:
    static Logger& instance() {
        static Logger inst;
        return inst;
    }

    void log(const std::string& msg) {
        std::cout << "[LOG] " << msg << '\n';
    }

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    Logger() = default;
};

void run() {
    demo::section("Singleton");
    Logger::instance().log("First call");
    Logger::instance().log("Same instance");
}

}  // namespace creational::singleton
