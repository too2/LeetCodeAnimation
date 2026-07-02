#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace behavioral::mediator {

class Mediator;

class Colleague {
public:
    explicit Colleague(Mediator& mediator, std::string name)
        : mediator_(mediator), name_(std::move(name)) {}

    void send(const std::string& msg);
    void receive(const std::string& from, const std::string& msg);

    const std::string& name() const { return name_; }

protected:
    Mediator& mediator_;

private:
    std::string name_;
};

class Mediator {
public:
    void add(Colleague* c) { colleagues_.push_back(c); }

    void relay(const Colleague& sender, const std::string& msg) {
        for (auto* c : colleagues_) {
            if (c != &sender) {
                c->receive(sender.name(), msg);
            }
        }
    }

private:
    std::vector<Colleague*> colleagues_;
};

void Colleague::send(const std::string& msg) {
    std::cout << name_ << " sends: " << msg << '\n';
    mediator_.relay(*this, msg);
}

void Colleague::receive(const std::string& from, const std::string& msg) {
    std::cout << name_ << " received from " << from << ": " << msg << '\n';
}

void run() {
    demo::section("Mediator");
    Mediator chat;
    Colleague alice(chat, "Alice");
    Colleague bob(chat, "Bob");
    chat.add(&alice);
    chat.add(&bob);
    alice.send("Hi everyone!");
}

}  // namespace behavioral::mediator
