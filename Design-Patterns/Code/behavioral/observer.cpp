#include "demo_utils.h"
#include <iostream>
#include <string>
#include <vector>

namespace behavioral::observer {

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& event) = 0;
};

class Subject {
public:
    void attach(Observer* obs) { observers_.push_back(obs); }

    void notify(const std::string& event) {
        for (auto* obs : observers_) {
            obs->update(event);
        }
    }

private:
    std::vector<Observer*> observers_;
};

class LoggerObserver : public Observer {
public:
    void update(const std::string& event) override {
        std::cout << "[Logger] " << event << '\n';
    }
};

class MetricsObserver : public Observer {
public:
    void update(const std::string& event) override {
        std::cout << "[Metrics] record: " << event << '\n';
    }
};

void run() {
    demo::section("Observer");
    Subject subject;
    LoggerObserver logger;
    MetricsObserver metrics;
    subject.attach(&logger);
    subject.attach(&metrics);
    subject.notify("user_logged_in");
}

}  // namespace behavioral::observer
