#include "Kingdom.h"
#include <iostream>
#include <cctype> 

static bool isValidName(const std::string& name) {
    if (name.empty() || name.length() > 15) return false;
    for (char c : name) {
        if (!std::islower(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

ThroneInheritance::ThroneInheritance (std::string king, OrderBuilder* b) {

    kingName = king;
    builder = b; 
    people[kingName] = new Person(kingName);
     // короля кладем в словарь
}

ThroneInheritance::~ThroneInheritance() {
    for (auto pair : people) {

        delete pair.second; // second указатель на Person

    }
}

void ThroneInheritance::birth(std::string parent, std::string child) {

    if (!isValidName(parent)) {
        std::cout << "Ошибка: имя родителя '" << parent 
                  << "' должно содержать 1-15 строчных английских букв!\n";
        return;
    }
    if (!isValidName(child)) {
        std::cout << "Ошибка: имя ребёнка '" << child 
                  << "' должно содержать 1-15 строчных английских букв!\n";
        return;
    }
    if (people.find(parent) == people.end()) {
        std::cout << "Ошибка: родитель '" << parent << "' не найден!\n";
        return;
    }
    if (people.find(child) != people.end()) {
        std::cout << "Ошибка: человек с именем '" << child << "' уже есть!\n";
        return;
    }

    Person* newChild = new Person(child);
    
    people[child] = newChild;
    
    people[parent]->addChild(newChild);
}

void ThroneInheritance::death(std::string name) {

    if (!isValidName(name)) {
        std::cout << "Ошибка: имя '" << name 
                  << "' должно содержать 1-15 строчных английских букв!\n";
        return;
    }

    if (people.find(name) != people.end()) {

        people[name]->die();
        std::cout << name << " умер.\n";

    } else {

        std::cout << "Ошибка: человек '" << name << "' не найден!\n";

    }
}

std::vector<std::string> ThroneInheritance::getInheritanceOrder() {
   
    return builder->getOrder(people[kingName]);
}

Person* ThroneInheritance::getKing() {
    return people[kingName];
}