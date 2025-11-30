#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>

class Receiver {
public:
    void actionA() { std::cout << "Выполнено действие A" << std::endl; }
    void actionB() { std::cout << "Выполнено действие B" << std::endl; }
};

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class ActionACommand : public Command {
private:
    Receiver* receiver;
public:
    ActionACommand(Receiver* r) : receiver(r) {}
    void execute() override { receiver->actionA(); }
    void undo() override { std::cout << "Отменено действие A" << std::endl; }
};

class ActionBCommand : public Command {
private:
    Receiver* receiver;
public:
    ActionBCommand(Receiver* r) : receiver(r) {}
    void execute() override { receiver->actionB(); }
    void undo() override { std::cout << "Отменено действие B" << std::endl; }
};

class Invoker {
private:
    std::vector<std::unique_ptr<Command>> history;
public:
    void executeCommand(std::unique_ptr<Command> cmd) {
        cmd->execute();
        history.push_back(std::move(cmd));
    }

    void undoLast() {
        if (!history.empty()) {
            auto& last = history.back();
            last->undo();
            history.pop_back();
        }
    }
};

void CommandDemo() {
    Receiver receiver;
    Invoker invoker;

    invoker.executeCommand(std::make_unique<ActionACommand>(&receiver));
    invoker.executeCommand(std::make_unique<ActionBCommand>(&receiver));

    invoker.undoLast();
    invoker.undoLast();
}