#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>

namespace creational::prototype {

class Shape {
public:
    virtual ~Shape() = default;
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual void draw() const = 0;
};

class Circle : public Shape {
public:
    explicit Circle(int radius) : radius_(radius) {}

    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Circle>(*this);
    }

    void draw() const override {
        std::cout << "Draw circle, radius=" << radius_ << '\n';
    }

private:
    int radius_;
};

void run() {
    demo::section("Prototype");
    Circle original(10);
    auto copy = original.clone();
    original.draw();
    copy->draw();
}

}  // namespace creational::prototype
