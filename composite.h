#pragma once
#include <iostream>
#include <vector>
#include <string>

class AccessControl {
public:
    virtual ~AccessControl() = default;
    virtual void grantAccess() = 0;
    virtual void revokeAccess() = 0;
};

class User : public AccessControl {
private:
    std::string name;
public:
    User(const std::string& n) : name(n) {}
    void grantAccess() override {
        std::cout << "Доступ выдан пользователю: " << name << std::endl;
    }
    void revokeAccess() override {
        std::cout << "Доступ отозван у пользователя: " << name << std::endl;
    }
};

class Group : public AccessControl {
private:
    std::string name;
    std::vector<std::unique_ptr<AccessControl>> members;
public:
    Group(const std::string& n) : name(n) {}
    void addMember(std::unique_ptr<AccessControl> member) {
        members.push_back(std::move(member));
    }
    void grantAccess() override {
        std::cout << "Группа " << name << " получает доступ:" << std::endl;
        for (auto& member : members) member->grantAccess();
    }
    void revokeAccess() override {
        std::cout << "Группа " << name << " теряет доступ:" << std::endl;
        for (auto& member : members) member->revokeAccess();
    }
};

void CompositeDemo() {
    auto user1 = std::make_unique<User>("Alice");
    auto user2 = std::make_unique<User>("Bob");

    auto group = std::make_unique<Group>("Администраторы");
    group->addMember(std::move(user1));
    group->addMember(std::move(user2));

    group->grantAccess();
    group->revokeAccess();
}