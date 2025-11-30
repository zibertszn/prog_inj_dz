#pragma once
#include <iostream>
#include <string>
#include <vector>

class SecurityConfig {
public:
    std::string encryption;
    bool firewallEnabled;
    int logLevel;
    std::vector<std::string> allowedIPs;

    void print() const {
        std::cout << "Конфигурация безопасности:\n"
            << "  Шифрование: " << encryption << "\n"
            << "  Фаервол: " << (firewallEnabled ? "вкл" : "выкл") << "\n"
            << "  Уровень логирования: " << logLevel << "\n"
            << "  Разрешенные IP: ";
        for (const auto& ip : allowedIPs) std::cout << ip << " ";
        std::cout << std::endl;
    }
};

class SecurityConfigBuilder {
private:
    SecurityConfig config;

public:
    SecurityConfigBuilder& setEncryption(const std::string& enc) {
        config.encryption = enc;
        return *this;
    }

    SecurityConfigBuilder& enableFirewall(bool enabled) {
        config.firewallEnabled = enabled;
        return *this;
    }

    SecurityConfigBuilder& setLogLevel(int level) {
        config.logLevel = level;
        return *this;
    }

    SecurityConfigBuilder& addAllowedIP(const std::string& ip) {
        config.allowedIPs.push_back(ip);
        return *this;
    }

    SecurityConfig build() const {
        return config;
    }
};

void BuilderDemo() {
    SecurityConfig config = SecurityConfigBuilder()
        .setEncryption("AES-256")
        .enableFirewall(true)
        .setLogLevel(3)
        .addAllowedIP("192.168.1.1")
        .addAllowedIP("10.0.0.1")
        .build();

    config.print();
}
