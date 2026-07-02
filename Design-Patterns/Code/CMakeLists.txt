cmake_minimum_required(VERSION 3.14)
project(DesignPatternsDemo CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(design_patterns_demo
    main.cpp
    creational/singleton.cpp
    creational/factory_method.cpp
    creational/abstract_factory.cpp
    creational/builder.cpp
    creational/prototype.cpp
    structural/adapter.cpp
    structural/bridge.cpp
    structural/composite.cpp
    structural/decorator.cpp
    structural/facade.cpp
    structural/flyweight.cpp
    structural/proxy.cpp
    behavioral/chain_of_responsibility.cpp
    behavioral/command.cpp
    behavioral/interpreter.cpp
    behavioral/iterator.cpp
    behavioral/mediator.cpp
    behavioral/memento.cpp
    behavioral/observer.cpp
    behavioral/state.cpp
    behavioral/strategy.cpp
    behavioral/template_method.cpp
    behavioral/visitor.cpp
)

target_include_directories(design_patterns_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
