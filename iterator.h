#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>

class LogEntry {
public:
    std::string message;
    int level;
    LogEntry(const std::string& msg, int lvl) : message(msg), level(lvl) {}
};

class LogCollection {
private:
    std::vector<LogEntry> logs;
public:
    void add(const LogEntry& entry) { logs.push_back(entry); }

    class Iterator {
    private:
        LogCollection* collection;
        size_t index;
    public:
        Iterator(LogCollection* c) : collection(c), index(0) {}
        bool hasNext() { return index < collection->logs.size(); }
        LogEntry next() { return collection->logs[index++]; }
    };

    Iterator createIterator() { return Iterator(this); }
};

void IteratorDemo() {
    LogCollection logs;
    logs.add(LogEntry("Ошибка подключения", 1));
    logs.add(LogEntry("Пользователь вошел", 2));
    logs.add(LogEntry("Данные сохранены", 3));

    auto it = logs.createIterator();
    while (it.hasNext()) {
        auto entry = it.next();
        std::cout << "Лог [Уровень " << entry.level << "]: " << entry.message << std::endl;
    }
}