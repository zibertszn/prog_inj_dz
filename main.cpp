#include <iostream>
#include <memory>
#include <vector>

#include "factory_method.h"
#include "abstract_factory.h"
#include "builder.h"
#include "prototype.h"
#include "singleton.h"
#include "adapter.h"
#include "bridge.h"
#include "composite.h"
#include "decorator.h"
#include "facade.h"
#include "proxy.h"
#include "chain_of_responsibility.h"
#include "command.h"
#include "iterator.h"
#include "mediator.h"
#include "memento.h"
#include "observer.h"
#include "state.h"
#include "strategy.h"
#include "template_method.h"
#include "visitor.h"

int main() {
    std::cout << "\n[Factory Method]\n";
    FactoryMethodDemo();

    std::cout << "\n[Abstract Factory]\n";
    AbstractFactoryDemo();

    std::cout << "\n[Builder]\n";
    BuilderDemo();

    std::cout << "\n[Prototype]\n";
    PrototypeDemo();

    std::cout << "\n[Singleton]\n";
    SingletonDemo();

    std::cout << "\n[Adapter]\n";
    AdapterDemo();

    std::cout << "\n[Bridge]\n";
    BridgeDemo();

    std::cout << "\n[Composite]\n";
    CompositeDemo();

    std::cout << "\n[Decorator]\n";
    DecoratorDemo();

    std::cout << "\n[Facade]\n";
    FacadeDemo();


    std::cout << "\n[Proxy]";
    ProxyDemo();

    std::cout << "\n[Chain of Responsibility]\n";
    ChainOfResponsibilityDemo();

    std::cout << "\n[Command]\n";
    CommandDemo();

    std::cout << "\n[Iterator]\n";
    IteratorDemo();

    std::cout << "\n[Mediator]\n";
    MediatorDemo();

    std::cout << "\n[Memento]\n";
    MementoDemo();

    std::cout << "\n[Observer]\n";
    ObserverDemo();

    std::cout << "\n[State]\n";
    StateDemo();

    std::cout << "\n[Strategy]\n";
    StrategyDemo();

    std::cout << "\n[Template Method]\n";
    TemplateMethodDemo();

    std::cout << "\n[Visitor]\n";
    VisitorDemo();

    return 0;
}