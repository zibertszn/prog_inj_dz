#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& message) = 0;
};

class Subject {
private:
    std::vector<std::unique_ptr<Observer>> observers;
public:
    void addObserver(std::unique_ptr<Observer> observer) {
        observers.push_back(std::move(observer));
    }
    void notify(const std::string& message) {
        for (auto& obs : observers) {
            obs->update(message);
        }
    }
};

class SecurityAlert : public Observer {
public:
    void update(const std::string& message) override {
        std::cout << "[Оповещение безопасности] " << message << std::endl;
    }
};

class LogWriter : public Observer {
public:
    void update(const std::string& message) override {
        std::cout << "[Лог] " << message << std::endl;
    }
};

void ObserverDemo() {
    Subject securitySystem;
    securitySystem.addObserver(std::make_unique<SecurityAlert>());
    securitySystem.addObserver(std::make_unique<LogWriter>());

    securitySystem.notify("Обнаружена попытка несанкционированного доступа!");
    securitySystem.notify("Система безопасности перезагружена.");
}