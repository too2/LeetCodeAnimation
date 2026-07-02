#include "demo_utils.h"
#include <iostream>
#include <string>
#include <vector>

namespace behavioral::visitor {

class Circle;
class Rectangle;

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Circle& c) = 0;
    virtual void visit(Rectangle& r) = 0;
};

class Shape {
public:
    virtual ~Shape() = default;
    virtual void accept(Visitor& v) = 0;
};

class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}
    void accept(Visitor& v) override { v.visit(*this); }
    double radius() const { return radius_; }

private:
    double radius_;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width_(w), height_(h) {}
    void accept(Visitor& v) override { v.visit(*this); }
    double width() const { return width_; }
    double height() const { return height_; }

private:
    double width_, height_;
};

class AreaVisitor : public Visitor {
public:
    void visit(Circle& c) override {
        total_ += 3.14159 * c.radius() * c.radius();
    }

    void visit(Rectangle& r) override {
        total_ += r.width() * r.height();
    }

    double total() const { return total_; }

private:
    double total_ = 0;
};

void run() {
    demo::section("Visitor");
    std::vector<Shape*> shapes;
    Circle circle(2);
    Rectangle rect(3, 4);
    shapes.push_back(&circle);
    shapes.push_back(&rect);

    AreaVisitor visitor;
    for (auto* s : shapes) {
        s->accept(visitor);
    }
    std::cout << "Total area ≈ " << visitor.total() << '\n';
}

}  // namespace behavioral::visitor
