#pragma once
#include <iostream>
#include <memory>
#include <string>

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
    void render() const override { std::cout << "[Windows] Кнопка для GUI" << std::endl; }
};

class WinCheckbox : public Checkbox {
public:
    void render() const override { std::cout << "[Windows] Чекбокс для GUI" << std::endl; }
};

class MacButton : public Button {
public:
    void render() const override { std::cout << "[macOS] Кнопка для GUI" << std::endl; }
};

class MacCheckbox : public Checkbox {
public:
    void render() const override { std::cout << "[macOS] Чекбокс для GUI" << std::endl; }
};

class GUIFactory {
public:
    virtual ~GUIFactory() = default;
    virtual std::unique_ptr<Button> createButton() const = 0;
    virtual std::unique_ptr<Checkbox> createCheckbox() const = 0;
};

class WinFactory : public GUIFactory {
public:
    std::unique_ptr<Button> createButton() const override {
        return std::make_unique<WinButton>();
    }
    std::unique_ptr<Checkbox> createCheckbox() const override {
        return std::make_unique<WinCheckbox>();
    }
};

class MacFactory : public GUIFactory {
public:
    std::unique_ptr<Button> createButton() const override {
        return std::make_unique<MacButton>();
    }
    std::unique_ptr<Checkbox> createCheckbox() const override {
        return std::make_unique<MacCheckbox>();
    }
};

void AbstractFactoryDemo() {
    std::unique_ptr<GUIFactory> factory = std::make_unique<WinFactory>();
    auto button = factory->createButton();
    auto checkbox = factory->createCheckbox();
    button->render();
    checkbox->render();

    factory = std::make_unique<MacFactory>();
    button = factory->createButton();
    checkbox = factory->createCheckbox();
    button->render();
    checkbox->render();
}