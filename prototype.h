#pragma once
#include <iostream>
#include <memory>
#include <string>

class Configuration {
public:
    virtual ~Configuration() = default;
    virtual std::unique_ptr<Configuration> clone() const = 0;
    virtual void display() const = 0;
};

class BasicConfig : public Configuration {
private:
    std::string name;
    int version;

public:
    BasicConfig(const std::string& n, int v) : name(n), version(v) {}

    std::unique_ptr<Configuration> clone() const override {
        return std::make_unique<BasicConfig>(name, version);
    }

    void display() const override {
        std::cout << "Конфиг: " << name << ", версия " << version << std::endl;
    }
};

void PrototypeDemo() {
    auto base = std::make_unique<BasicConfig>("Базовая", 1);
    base->display();

    auto cloned = base->clone();
    cloned->display();
}
