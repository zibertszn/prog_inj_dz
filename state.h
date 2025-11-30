#pragma once
#include <iostream>
#include <string>
#include <memory>

class AuthenticationContext;

class AuthState {
public:
    virtual ~AuthState() = default;
    virtual void login(AuthenticationContext* context, const std::string& user, const std::string& pass) = 0;
    virtual void logout(AuthenticationContext* context) = 0;
    virtual std::string getStatus() const = 0;
};

class LoggedOutState : public AuthState {
public:
    void login(AuthenticationContext* context, const std::string& user, const std::string& pass) override;
    void logout(AuthenticationContext* context) override;
    std::string getStatus() const override;
};

class LoggedInState : public AuthState {
public:
    void login(AuthenticationContext* context, const std::string& user, const std::string& pass) override;
    void logout(AuthenticationContext* context) override;
    std::string getStatus() const override;
};

class AuthenticationContext {
private:
    std::unique_ptr<AuthState> state;
public:
    AuthenticationContext() : state(std::make_unique<LoggedOutState>()) {}
    void setState(std::unique_ptr<AuthState> s) { state = std::move(s); }
    void login(const std::string& user, const std::string& pass) {
        state->login(this, user, pass);
    }
    void logout() {
        state->logout(this);
    }
    std::string getStatus() const { return state->getStatus(); }
};


void LoggedOutState::login(AuthenticationContext* context, const std::string& user, const std::string& pass) {
    if (user == "admin" && pass == "secret") {
        std::cout << "Успешный вход" << std::endl;
        context->setState(std::make_unique<LoggedInState>());
    }
    else {
        std::cout << "Ошибка входа" << std::endl;
    }
}

void LoggedOutState::logout(AuthenticationContext* context) {
    std::cout << "Вы уже вышли" << std::endl;
}

std::string LoggedOutState::getStatus() const {
    return "Выход";
}

void LoggedInState::login(AuthenticationContext* context, const std::string& user, const std::string& pass) {
    std::cout << "Вы уже вошли" << std::endl;
}

void LoggedInState::logout(AuthenticationContext* context) {
    std::cout << "Выход выполнен" << std::endl;
    context->setState(std::make_unique<LoggedOutState>());
}

std::string LoggedInState::getStatus() const {
    return "Вход";
}

void StateDemo() {
    AuthenticationContext auth;
    std::cout << "Статус: " << auth.getStatus() << std::endl;

    auth.login("admin", "wrong");
    auth.login("admin", "secret");
    std::cout << "Статус: " << auth.getStatus() << std::endl;

    auth.logout();
    std::cout << "Статус: " << auth.getStatus() << std::endl;
}