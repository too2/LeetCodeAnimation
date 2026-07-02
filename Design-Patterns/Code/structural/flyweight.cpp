#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

namespace structural::flyweight {

class TreeType {
public:
    TreeType(std::string name, std::string color, std::string texture)
        : name_(std::move(name)), color_(std::move(color)), texture_(std::move(texture)) {}

    void draw(int x, int y) const {
        std::cout << "Draw " << name_ << " (" << color_ << ", " << texture_
                  << ") at (" << x << "," << y << ")\n";
    }

private:
    std::string name_, color_, texture_;
};

class TreeFactory {
public:
    std::shared_ptr<TreeType> getTreeType(const std::string& name,
                                          const std::string& color,
                                          const std::string& texture) {
        std::string key = name + color + texture;
        auto it = cache_.find(key);
        if (it != cache_.end()) return it->second;
        auto type = std::make_shared<TreeType>(name, color, texture);
        cache_[key] = type;
        return type;
    }

private:
    std::unordered_map<std::string, std::shared_ptr<TreeType>> cache_;
};

class Tree {
public:
    Tree(std::shared_ptr<TreeType> type, int x, int y) : type_(std::move(type)), x_(x), y_(y) {}

    void draw() const { type_->draw(x_, y_); }

private:
    std::shared_ptr<TreeType> type_;
    int x_, y_;
};

void run() {
    demo::section("Flyweight");
    TreeFactory factory;
    auto oak = factory.getTreeType("Oak", "Green", "Rough");
    Tree t1(oak, 1, 2);
    Tree t2(oak, 3, 4);  // 共享 TreeType
    t1.draw();
    t2.draw();
}

}  // namespace structural::flyweight
