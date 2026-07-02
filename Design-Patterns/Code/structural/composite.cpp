#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace structural::composite {

class Component {
public:
    virtual ~Component() = default;
    virtual void show(int depth = 0) const = 0;
};

class File : public Component {
public:
    explicit File(std::string name) : name_(std::move(name)) {}

    void show(int depth = 0) const override {
        std::cout << std::string(depth * 2, ' ') << "File: " << name_ << '\n';
    }

private:
    std::string name_;
};

class Directory : public Component {
public:
    explicit Directory(std::string name) : name_(std::move(name)) {}

    void add(std::unique_ptr<Component> child) {
        children_.push_back(std::move(child));
    }

    void show(int depth = 0) const override {
        std::cout << std::string(depth * 2, ' ') << "Dir: " << name_ << '\n';
        for (const auto& child : children_) {
            child->show(depth + 1);
        }
    }

private:
    std::string name_;
    std::vector<std::unique_ptr<Component>> children_;
};

void run() {
    demo::section("Composite");
    Directory root("root");
    auto docs = std::make_unique<Directory>("docs");
    docs->add(std::make_unique<File>("readme.md"));
    docs->add(std::make_unique<File>("guide.md"));
    root.add(std::move(docs));
    root.add(std::make_unique<File>("main.cpp"));
    root.show();
}

}  // namespace structural::composite
