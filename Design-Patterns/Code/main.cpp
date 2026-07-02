#include "patterns.h"
#include <iostream>

int main() {
    std::cout << "C++ Design Patterns Demo (GoF 23)\n";

    // Creational
    creational::singleton::run();
    creational::factory_method::run();
    creational::abstract_factory::run();
    creational::builder::run();
    creational::prototype::run();

    // Structural
    structural::adapter::run();
    structural::bridge::run();
    structural::composite::run();
    structural::decorator::run();
    structural::facade::run();
    structural::flyweight::run();
    structural::proxy::run();

    // Behavioral
    behavioral::chain_of_responsibility::run();
    behavioral::command::run();
    behavioral::interpreter::run();
    behavioral::iterator::run();
    behavioral::mediator::run();
    behavioral::memento::run();
    behavioral::observer::run();
    behavioral::state::run();
    behavioral::strategy::run();
    behavioral::template_method::run();
    behavioral::visitor::run();

    std::cout << "\nAll 23 patterns demonstrated.\n";
    return 0;
}
