#pragma once
#include <string>
#include <iostream>

// Polymorphic Behaviour: virtual function overridden by subclasses
class Person {
protected:
    std::string name;
public:
    explicit Person(std::string n) : name(std::move(n)) {}
    virtual ~Person() = default;
    virtual void speak() const {
        std::cout << name << " says: hello.\n";
    }
    const std::string& getName() const { return name; }
};
