#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include "Person.h"
#include "OrderBuilder.h"

class ThroneInheritance {
private:
    std::string kingName;
    // хэш-таблица, ключ имя человека, значение указатель на него
    std::unordered_map<std::string, Person*> people; 
    
    OrderBuilder* builder; 

public:

    ThroneInheritance (std::string king, OrderBuilder* b);
    ~ThroneInheritance (); 

    void birth(std::string parent, std::string child);
    void death(std::string name);
    std::vector<std::string> getInheritanceOrder();
    Person* getKing();
};