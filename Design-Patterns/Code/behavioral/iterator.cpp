#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace behavioral::iterator {

template <typename T>
class Iterator {
public:
    virtual ~Iterator() = default;
    virtual bool hasNext() const = 0;
    virtual T next() = 0;
};

template <typename T>
class Iterable {
public:
    virtual ~Iterable() = default;
    virtual std::unique_ptr<Iterator<T>> createIterator() = 0;
};

class NameRepository : public Iterable<std::string> {
public:
    void add(std::string name) { names_.push_back(std::move(name)); }

    class NameIterator : public Iterator<std::string> {
    public:
        explicit NameIterator(const std::vector<std::string>& names) : names_(names) {}

        bool hasNext() const override { return index_ < names_.size(); }

        std::string next() override { return names_[index_++]; }

    private:
        const std::vector<std::string>& names_;
        size_t index_ = 0;
    };

    std::unique_ptr<Iterator<std::string>> createIterator() override {
        return std::make_unique<NameIterator>(names_);
    }

private:
    std::vector<std::string> names_;
};

void run() {
    demo::section("Iterator");
    NameRepository repo;
    repo.add("Alice");
    repo.add("Bob");
    auto it = repo.createIterator();
    while (it->hasNext()) {
        std::cout << it->next() << '\n';
    }
}

}  // namespace behavioral::iterator
