#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>

class Mediator;

class Component {
protected:
    Mediator* mediator;
public:
    void setMediator(Mediator* m) { mediator = m; }
    virtual ~Component() = default;
    virtual void send(const std::string& message) = 0;
    virtual void receive(const std::string& message) = 0;
};

class Mediator {
public:
    virtual ~Mediator() = default;
    virtual void notify(Component* sender, const std::string& message) = 0;
};

class ConcreteMediator : public Mediator {
private:
    Component* componentA;
    Component* componentB;
public:
    void setComponents(Component* a, Component* b) {
        componentA = a;
        componentB = b;
        componentA->setMediator(this);
        componentB->setMediator(this);
    }

    void notify(Component* sender, const std::string& message) override {
        if (sender == componentA) {
            componentB->receive(message);
        }
        else if (sender == componentB) {
            componentA->receive(message);
        }
    }
};

class ConcreteComponentA : public Component {
public:
    void send(const std::string& message) override {
        std::cout << "A отправляет: " << message << std::endl;
        mediator->notify(this, message);
    }
    void receive(const std::string& message) override {
        std::cout << "A получил: " << message << std::endl;
    }
};

class ConcreteComponentB : public Component {
public:
    void send(const std::string& message) override {
        std::cout << "B отправляет: " << message << std::endl;
        mediator->notify(this, message);
    }
    void receive(const std::string& message) override {
        std::cout << "B получил: " << message << std::endl;
    }
};

void MediatorDemo() {
    auto mediator = std::make_unique<ConcreteMediator>();
    auto compA = std::make_unique<ConcreteComponentA>();
    auto compB = std::make_unique<ConcreteComponentB>();

    mediator->setComponents(compA.get(), compB.get());

    compA->send("Привет от A!");
    compB->send("Привет от B!");
}