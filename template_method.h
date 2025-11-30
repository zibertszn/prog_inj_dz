#include <iostream>
#include <string>
#include <memory>

class AuthenticationProcess {
public:
    virtual ~AuthenticationProcess() = default;
    void authenticate() {
        std::cout << "Начало аутентификации..." << std::endl;
        validateCredentials();
        checkPermissions();
        finalize();
        std::cout << "Аутентификация завершена." << std::endl;
    }

protected:
    virtual void validateCredentials() = 0;
    virtual void checkPermissions() = 0;
    virtual void finalize() = 0;
};

class PasswordAuth : public AuthenticationProcess {
protected:
    void validateCredentials() override {
        std::cout << "  Проверка пароля..." << std::endl;
    }
    void checkPermissions() override {
        std::cout << "  Проверка прав доступа..." << std::endl;
    }
    void finalize() override {
        std::cout << "  Сессия создана." << std::endl;
    }
};

class BiometricAuth : public AuthenticationProcess {
protected:
    void validateCredentials() override {
        std::cout << "  Сканирование отпечатка..." << std::endl;
    }
    void checkPermissions() override {
        std::cout << "  Проверка биометрических прав..." << std::endl;
    }
    void finalize() override {
        std::cout << "  Биометрическая сессия активна." << std::endl;
    }
};

void TemplateMethodDemo() {
    std::unique_ptr<AuthenticationProcess> auth = std::make_unique<PasswordAuth>();
    auth->authenticate();

    auth = std::make_unique<BiometricAuth>();
    auth->authenticate();
}
