#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>

namespace creational::abstract_factory {

class Button {
public:
    virtual ~Button() = default;
    virtual void render() const = 0;
};

class Checkbox {
public:
    virtual ~Checkbox() = default;
    virtual void render() const = 0;
};

class WinButton : public Button {
public:
    void render() const override { std::cout << "Render Windows button\n"; }
};

class WinCheckbox : public Checkbox {
public:
    void render() const override { std::cout << "Render Windows checkbox\n"; }
};

class MacButton : public Button {
public:
    void render() const override { std::cout << "Render macOS button\n"; }
};

class MacCheckbox : public Checkbox {
public:
    void render() const override { std::cout << "Render macOS checkbox\n"; }
};

class GUIFactory {
public:
    virtual ~GUIFactory() = default;
    virtual std::unique_ptr<Button> createButton() = 0;
    virtual std::unique_ptr<Checkbox> createCheckbox() = 0;
};

class WinFactory : public GUIFactory {
public:
    std::unique_ptr<Button> createButton() override { return std::make_unique<WinButton>(); }
    std::unique_ptr<Checkbox> createCheckbox() override { return std::make_unique<WinCheckbox>(); }
};

class MacFactory : public GUIFactory {
public:
    std::unique_ptr<Button> createButton() override { return std::make_unique<MacButton>(); }
    std::unique_ptr<Checkbox> createCheckbox() override { return std::make_unique<MacCheckbox>(); }
};

void renderUI(GUIFactory& factory) {
    auto btn = factory.createButton();
    auto box = factory.createCheckbox();
    btn->render();
    box->render();
}

void run() {
    demo::section("Abstract Factory");
    WinFactory win;
    MacFactory mac;
    renderUI(win);
    renderUI(mac);
}

}  // namespace creational::abstract_factory
