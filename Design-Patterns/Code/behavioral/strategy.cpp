#include "demo_utils.h"
#include <iostream>
#include <memory>

namespace behavioral::strategy {

class SortStrategy {
public:
    virtual ~SortStrategy() = default;
    virtual void sort(int* data, size_t n) const = 0;
};

class QuickSort : public SortStrategy {
public:
    void sort(int* data, size_t n) const override {
        std::cout << "QuickSort on " << n << " elements\n";
        (void)data;
    }
};

class MergeSort : public SortStrategy {
public:
    void sort(int* data, size_t n) const override {
        std::cout << "MergeSort on " << n << " elements\n";
        (void)data;
    }
};

class Sorter {
public:
    explicit Sorter(std::unique_ptr<SortStrategy> strategy)
        : strategy_(std::move(strategy)) {}

    void setStrategy(std::unique_ptr<SortStrategy> strategy) {
        strategy_ = std::move(strategy);
    }

    void sort(int* data, size_t n) { strategy_->sort(data, n); }

private:
    std::unique_ptr<SortStrategy> strategy_;
};

void run() {
    demo::section("Strategy");
    int data[] = {3, 1, 4, 1, 5};
    Sorter sorter(std::make_unique<QuickSort>());
    sorter.sort(data, 5);
    sorter.setStrategy(std::make_unique<MergeSort>());
    sorter.sort(data, 5);
}

}  // namespace behavioral::strategy
