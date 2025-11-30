#pragma once
#include <iostream>
#include <string>
#include <memory>

class Handler {
protected:
    std::unique_ptr<Handler> next;
public:
    virtual ~Handler() = default;
    void setNext(std::unique_ptr<Handler> h) {
        next = std::move(h);
    }
    virtual void handleRequest(const std::string& request) = 0;

    void passToNext(const std::string& request) {
        if (next) next->handleRequest(request);
    }
};

class SpamFilter : public Handler {
public:
    void handleRequest(const std::string& request) override {
        if (request.find("SPAM") != std::string::npos) {
            std::cout << "Фильтр спама: заблокировано сообщение: " << request << std::endl;
            return;
        }
        passToNext(request);
    }
};

class VirusFilter : public Handler {
public:
    void handleRequest(const std::string& request) override {
        if (request.find("VIRUS") != std::string::npos) {
            std::cout << "Фильтр вирусов: заблокировано сообщение: " << request << std::endl;
            return;
        }
        passToNext(request);
    }
};

class AuthFilter : public Handler {
public:
    void handleRequest(const std::string& request) override {
        if (request.find("AUTH") != std::string::npos) {
            std::cout << "Фильтр аутентификации: сообщение прошло: " << request << std::endl;
            return;
        }
        passToNext(request);
    }
};

void ChainOfResponsibilityDemo() {
    auto spam = std::make_unique<SpamFilter>();
    auto virus = std::make_unique<VirusFilter>();
    auto auth = std::make_unique<AuthFilter>();

    spam->setNext(std::move(virus));

    spam->handleRequest("Это SPAM сообщение");
    spam->handleRequest("Это VIRUS сообщение");
    spam->handleRequest("Это AUTH сообщение");
    spam->handleRequest("Нормальное сообщение");
}