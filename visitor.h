#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>

class Element {
public:
    virtual ~Element() = default;
    virtual void accept(class Visitor* visitor) = 0;
};

class DataElement : public Element {
private:
    std::string data;
public:
    DataElement(const std::string& d) : data(d) {}
    void accept(Visitor* visitor) override;
    std::string getData() const { return data; }
};

class ConfigElement : public Element {
private:
    std::string name;
    int value;
public:
    ConfigElement(const std::string& n, int v) : name(n), value(v) {}
    void accept(Visitor* visitor) override;
    std::string getName() const { return name; }
    int getValue() const { return value; }
};

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(DataElement* element) = 0;
    virtual void visit(ConfigElement* element) = 0;
};

class XMLExporter : public Visitor {
public:
    void visit(DataElement* element) override {
        std::cout << "<data>" << element->getData() << "</data>" << std::endl;
    }
    void visit(ConfigElement* element) override {
        std::cout << "<config name=\"" << element->getName() << "\">" << element->getValue() << "</config>" << std::endl;
    }
};

class JSONExporter : public Visitor {
public:
    void visit(DataElement* element) override {
        std::cout << "\"data\": \"" << element->getData() << "\"" << std::endl;
    }
    void visit(ConfigElement* element) override {
        std::cout << "\"config_" << element->getName() << "\": " << element->getValue() << std::endl;
    }
};

void DataElement::accept(Visitor* visitor) {
    visitor->visit(this);
}

void ConfigElement::accept(Visitor* visitor) {
    visitor->visit(this);
}

void VisitorDemo() {
    std::vector<std::unique_ptr<Element>> elements;
    elements.push_back(std::make_unique<DataElement>("Секретные данные"));
    elements.push_back(std::make_unique<ConfigElement>("timeout", 30));

    XMLExporter xml;
    JSONExporter json;

    std::cout << "Экспорт в XML:" << std::endl;
    for (auto& elem : elements) {
        elem->accept(&xml);
    }

    std::cout << "\nЭкспорт в JSON:" << std::endl;
    for (auto& elem : elements) {
        elem->accept(&json);
    }
}