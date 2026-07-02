#include "demo_utils.h"
#include <iostream>
#include <string>
#include <vector>

namespace creational::builder {

class Pizza {
public:
    std::string size;
    std::vector<std::string> toppings;

    void describe() const {
        std::cout << "Pizza size=" << size << ", toppings: ";
        for (const auto& t : toppings) std::cout << t << ' ';
        std::cout << '\n';
    }
};

class PizzaBuilder {
public:
    PizzaBuilder& setSize(std::string size) {
        pizza_.size = std::move(size);
        return *this;
    }

    PizzaBuilder& addTopping(std::string topping) {
        pizza_.toppings.push_back(std::move(topping));
        return *this;
    }

    Pizza build() { return std::move(pizza_); }

private:
    Pizza pizza_;
};

void run() {
    demo::section("Builder");
    auto pizza = PizzaBuilder()
                     .setSize("Large")
                     .addTopping("Cheese")
                     .addTopping("Pepperoni")
                     .build();
    pizza.describe();
}

}  // namespace creational::builder
