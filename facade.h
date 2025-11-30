#pragma once
#include <iostream>
#include <string>

class Firewall {
public:
    void enable() { std::cout << "Фаервол включен" << std::endl; }
};

class Antivirus {
public:
    void scan() { std::cout << "Антивирус выполняет сканирование" << std::endl; }
};

class EncryptionService {
public:
    void activate() { std::cout << "Шифрование активировано" << std::endl; }
};

class SecuritySystem {
private:
    Firewall firewall;
    Antivirus antivirus;
    EncryptionService encryption;
public:
    void startFullProtection() {
        std::cout << "Запуск полной защиты..." << std::endl;
        firewall.enable();
        antivirus.scan();
        encryption.activate();
        std::cout << "Система защиты запущена!" << std::endl;
    }
};

void FacadeDemo() {
    SecuritySystem system;
    system.startFullProtection();
}