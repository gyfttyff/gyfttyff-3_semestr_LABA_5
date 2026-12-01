#pragma once
#include <vector>
#include <string>

class Person; 

// Интерфейс
class OrderBuilder {
public:
    virtual ~OrderBuilder() {} 
    
    virtual std::vector<std::string> getOrder(const Person* root) const = 0;
};

class PreorderBuilder : public OrderBuilder {
public:
    // Переопределяем
    std::vector<std::string> getOrder(const Person* root) const override; 

private:
    // обход дерева
    void dfs(const Person* node, std::vector<std::string>& result) const; 
};