#include "OrderBuilder.h"
#include "Person.h"

void PreorderBuilder::dfs(const Person* node, std::vector<std::string>& result) const {
    
    if (node == nullptr) return; 

    if (node->getIsAlive()) {
        result.push_back(node->getName());
    }

    const std::vector<Person*>& children = node->getChildren();

    for (Person* child : children) {
        dfs(child, result);
    }
}

std::vector<std::string> PreorderBuilder::getOrder(const Person* root) const {

    std::vector<std::string> result;
    dfs(root, result); 

    return result;
}