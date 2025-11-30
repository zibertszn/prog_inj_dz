#pragma once
#include <iostream>
#include <memory>
#include <string>

class Product {
public:
    virtual ~Product() = default;
    virtual std::string getName() const = 0;
};

class ConcreteProductA : public Product {
public:
    std::string getName() const override { return "Защита уровня A"; }
};

class ConcreteProductB : public Product {
public:
    std::string getName() const override { return "Защита уровня B"; }
};

class Creator {
public:
    virtual ~Creator() = default;
    virtual std::unique_ptr<Product> createProduct() const = 0;
    void operate() const {
        auto product = createProduct();
        std::cout << "Создано: " << product->getName() << std::endl;
    }
};

class SecurityCreatorA : public Creator {
public:
    std::unique_ptr<Product> createProduct() const override {
        return std::make_unique<ConcreteProductA>();
    }
};

class SecurityCreatorB : public Creator {
public:
    std::unique_ptr<Product> createProduct() const override {
        return std::make_unique<ConcreteProductB>();
    }
};

void FactoryMethodDemo() {
    SecurityCreatorA creatorA;
    creatorA.operate();

    SecurityCreatorB creatorB;
    creatorB.operate();
}