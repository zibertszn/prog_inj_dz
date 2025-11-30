#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <stack>

class ConfigurationMemento {
private:
    std::string state;
public:
    ConfigurationMemento(const std::string& s) : state(s) {}
    std::string getState() const { return state; }
};

class ConfigurationOriginator {
private:
    std::string state;
public:
    void setState(const std::string& s) { state = s; }
    std::string getState() const { return state; }
    std::unique_ptr<ConfigurationMemento> save() {
        return std::make_unique<ConfigurationMemento>(state);
    }
    void restore(std::unique_ptr<ConfigurationMemento> memento) {
        state = memento->getState();
    }
};

class ConfigurationCaretaker {
private:
    std::stack<std::unique_ptr<ConfigurationMemento>> history;
public:
    void backup(std::unique_ptr<ConfigurationMemento> memento) {
        history.push(std::move(memento));
    }
    std::unique_ptr<ConfigurationMemento> undo() {
        if (history.empty()) return nullptr;
        auto memento = std::move(history.top());
        history.pop();
        return memento;
    }
};

void MementoDemo() {
    ConfigurationOriginator config;
    ConfigurationCaretaker caretaker;

    config.setState("Настройки по умолчанию");
    caretaker.backup(config.save());

    config.setState("Настройки безопасности включены");
    caretaker.backup(config.save());

    config.setState("Настройки сети изменены");
    caretaker.backup(config.save());

    std::cout << "Текущее состояние: " << config.getState() << std::endl;

    auto memento = caretaker.undo();
    if (memento) config.restore(std::move(memento));
    std::cout << "Откат: " << config.getState() << std::endl;

    memento = caretaker.undo();
    if (memento) config.restore(std::move(memento));
    std::cout << "Откат: " << config.getState() << std::endl;
}