#pragma once
#include <iostream>
#include <string>

class LegacyLogger {
public:
    void oldLog(const std::string& msg) {
        std::cout << "[Legacy] " << msg << std::endl;
    }
};

class ModernLogger {
public:
    virtual ~ModernLogger() = default;
    virtual void log(const std::string& msg) = 0;
};

// Адаптер
class LoggerAdapter : public ModernLogger {
private:
    LegacyLogger legacy;

public:
    void log(const std::string& msg) override {
        legacy.oldLog(msg);
    }
};

void AdapterDemo() {
    ModernLogger* logger = new LoggerAdapter();
    logger->log("Привет из нового API!");
    delete logger;
}