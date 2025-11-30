#pragma once
#include <iostream>
#include <string>
#include <memory>

class Database {
public:
    void query(const std::string& sql) {
        std::cout << "Выполнение запроса: " << sql << std::endl;
    }
};

class DatabaseProxy {
private:
    std::unique_ptr<Database> db;
    std::string username;
    bool authenticated;

public:
    DatabaseProxy(const std::string& user) : username(user), authenticated(false) {}

    void authenticate(const std::string& password) {
        // Простая проверка (в реальности — хеш, БД и т.д.)
        if (password == "secret") {
            authenticated = true;
            std::cout << "Аутентификация успешна для " << username << std::endl;
        }
        else {
            std::cout << "Ошибка аутентификации!" << std::endl;
        }
    }

    void query(const std::string& sql) {
        if (!authenticated) {
            std::cout << "Доступ запрещен. Необходима аутентификация." << std::endl;
            return;
        }
        if (!db) db = std::make_unique<Database>();
        db->query(sql);
    }
};

void ProxyDemo() {
    DatabaseProxy proxy("admin");
    proxy.query("SELECT * FROM users"); // Отказано

    proxy.authenticate("wrong"); // Ошибка
    proxy.authenticate("secret"); // Успешно
    proxy.query("SELECT * FROM users"); // Успешно
}