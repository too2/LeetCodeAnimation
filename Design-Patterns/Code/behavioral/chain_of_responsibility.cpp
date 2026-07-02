#include "demo_utils.h"
#include <iostream>
#include <memory>

namespace behavioral::chain_of_responsibility {

class Handler {
public:
    virtual ~Handler() = default;

    void setNext(std::shared_ptr<Handler> next) { next_ = std::move(next); }

    void handle(int amount) {
        if (process(amount)) return;
        if (next_) next_->handle(amount);
        else std::cout << "No handler for amount " << amount << '\n';
    }

protected:
    virtual bool process(int amount) = 0;

private:
    std::shared_ptr<Handler> next_;
};

class Manager : public Handler {
protected:
    bool process(int amount) override {
        if (amount <= 1000) {
            std::cout << "Manager approved " << amount << '\n';
            return true;
        }
        return false;
    }
};

class Director : public Handler {
protected:
    bool process(int amount) override {
        if (amount <= 5000) {
            std::cout << "Director approved " << amount << '\n';
            return true;
        }
        return false;
    }
};

void run() {
    demo::section("Chain of Responsibility");
    auto manager = std::make_shared<Manager>();
    auto director = std::make_shared<Director>();
    manager->setNext(director);
    manager->handle(500);
    manager->handle(3000);
    manager->handle(9000);
}

}  // namespace behavioral::chain_of_responsibility
