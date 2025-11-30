#pragma once
#include <iostream>
#include <string>
#include <memory>

class DataProcessor {
public:
    virtual ~DataProcessor() = default;
    virtual std::string process(const std::string& data) = 0;
};

class BasicProcessor : public DataProcessor {
public:
    std::string process(const std::string& data) override {
        return "Обработка: " + data;
    }
};

class LoggingDecorator : public DataProcessor {
private:
    std::unique_ptr<DataProcessor> processor;
public:
    LoggingDecorator(std::unique_ptr<DataProcessor> p) : processor(std::move(p)) {}
    std::string process(const std::string& data) override {
        std::cout << "[Лог] Обработка данных: " << data << std::endl;
        return processor->process(data);
    }
};

class EncryptionDecorator : public DataProcessor {
private:
    std::unique_ptr<DataProcessor> processor;
public:
    EncryptionDecorator(std::unique_ptr<DataProcessor> p) : processor(std::move(p)) {}
    std::string process(const std::string& data) override {
        std::string result = processor->process(data);
        return "Шифрование: " + result;
    }
};

void DecoratorDemo() {
    auto processor = std::make_unique<BasicProcessor>();
    auto logged = std::make_unique<LoggingDecorator>(std::move(processor));
    auto encrypted = std::make_unique<EncryptionDecorator>(std::move(logged));

    std::cout << encrypted->process("Секрет") << std::endl;
}