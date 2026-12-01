#pragma once 
#include <vector>
#include <string>

class Person {

private: 

    std::string name;
    bool isAlive;
    std::vector<Person*> children;

public:

    Person(std::string per) : name(per), isAlive(true) {}

    void addChild(Person* child) {
        children.push_back(child);
    }

    std::string getName() const { 
        return name; 
    }
    
    bool getIsAlive() const { 
        return isAlive; 
    }

    void die() { 
        isAlive = false; 
    }

    const std::vector<Person*>& getChildren() const {
        return children;
    }

};