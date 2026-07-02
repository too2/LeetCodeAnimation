#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>

namespace structural::bridge {

class Renderer {
public:
    virtual ~Renderer() = default;
    virtual void drawCircle(float x, float y, float r) = 0;
};

class VectorRenderer : public Renderer {
public:
    void drawCircle(float x, float y, float r) override {
        std::cout << "Vector circle at (" << x << "," << y << ") r=" << r << '\n';
    }
};

class RasterRenderer : public Renderer {
public:
    void drawCircle(float x, float y, float r) override {
        std::cout << "Raster circle at (" << x << "," << y << ") r=" << r << '\n';
    }
};

class Shape {
public:
    Shape(std::shared_ptr<Renderer> renderer, std::string name)
        : renderer_(std::move(renderer)), name_(std::move(name)) {}

    virtual ~Shape() = default;

protected:
    std::shared_ptr<Renderer> renderer_;
    std::string name_;
};

class Circle : public Shape {
public:
    Circle(std::shared_ptr<Renderer> renderer, float x, float y, float r)
        : Shape(std::move(renderer), "Circle"), x_(x), y_(y), r_(r) {}

    void draw() {
        std::cout << name_ << ": ";
        renderer_->drawCircle(x_, y_, r_);
    }

private:
    float x_, y_, r_;
};

void run() {
    demo::section("Bridge");
    auto vector = std::make_shared<VectorRenderer>();
    auto raster = std::make_shared<RasterRenderer>();
    Circle c1(vector, 1, 2, 3);
    Circle c2(raster, 4, 5, 6);
    c1.draw();
    c2.draw();
}

}  // namespace structural::bridge
