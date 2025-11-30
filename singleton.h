#pragma once
#include <iostream>
#include <string>
#include <mutex>

class Logger {
private:
    static Logger* instance;
    static std::mutex mutex_;
    Logger() = default;

public:
    Logger(Logger const&) = delete;
    void operator=(Logger const&) = delete;

    static Logger* getInstance() {
        if (instance == nullptr) {
            std::lock_guard<std::mutex> lock(mutex_);
            if (instance == nullptr) {
                instance = new Logger();
            }
        }
        return instance;
    }

    void log(const std::string& message) {
        std::cout << "[LOG] " << message << std::endl;
    }
};

Logger* Logger::instance = nullptr;
std::mutex Logger::mutex_;

void SingletonDemo() {
    Logger* logger1 = Logger::getInstance();
    Logger* logger2 = Logger::getInstance();

    logger1->log("Первое сообщение");
    logger2->log("Второе сообщение");

    std::cout << "Объекты одинаковы: " << (logger1 == logger2 ? "да" : "нет") << std::endl;
}
