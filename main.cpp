#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include "Kingdom.h"
#include "OrderBuilder.h"

// Функция для парсинга массива строк из строки вида ["king","andy","bob"]
std::vector<std::string> parseStringArray(const std::string& s) {
    std::vector<std::string> result;
    std::string current;
    bool inString = false;
    
    for (char c : s) {
        if (c == '"') {
            inString = !inString;
        } else if (inString) {
            current += c;
        } else if (c == ',' || c == ']') {
            if (!current.empty()) {
                result.push_back(current);
                current.clear();
            }
        }
    }
    
    return result;
}

// Функция для парсинга массива массивов строк из строки вида [["king"],["king","andy"]]
std::vector<std::vector<std::string>> parseArgsArray(const std::string& s) {
    std::vector<std::vector<std::string>> result;
    std::string current;
    int bracketDepth = 0;
    
    for (char c : s) {
        if (c == '[') {
            bracketDepth++;
            if (bracketDepth == 2) {
                current.clear();
            }
        } else if (c == ']') {
            bracketDepth--;
            if (bracketDepth == 1) {
                result.push_back(parseStringArray("[" + current + "]"));
            }
        } else if (bracketDepth >= 2) {
            current += c;
        }
    }
    
    return result;
}

void printResult(const std::vector<std::string>& result) {
    std::cout << "[";
    for (size_t i = 0; i < result.size(); i++) {
        std::cout << "\"" << result[i] << "\"";
        if (i < result.size() - 1) std::cout << ", ";
    }
    std::cout << "]";
}

int main() {
    std::string commandsLine, argsLine;
    
    std::cout << "Введите массив команд (например, [\"ThroneInheritance\",\"birth\",\"getInheritanceOrder\"]):\n";
    std::getline(std::cin, commandsLine);
    
    std::cout << "Введите массив аргументов (например, [[\"king\"],[\"king\",\"andy\"],[null]]):\n";
    std::getline(std::cin, argsLine);
    
    // Парсим ввод
    std::vector<std::string> commands = parseStringArray(commandsLine);
    std::vector<std::vector<std::string>> args = parseArgsArray(argsLine);
    
    if (commands.size() != args.size()) {
        std::cerr << "Ошибка: количество команд и аргументов не совпадает!\n";
        return 1;
    }
    
    // Создаём алгоритм
    PreorderBuilder builder;
    ThroneInheritance* kingdom = nullptr;
    
    std::vector<std::string> output;
    
    // Выполняем каждую команду
    for (size_t i = 0; i < commands.size(); i++) {
         
        const std::string& cmd = commands[i];
        const std::vector<std::string>& arg = args[i];
        
        if (cmd == "ThroneInheritance") {

            if (arg.empty()) {  
                std::cout << "Ошибка: нет имени короля!\n";
                continue;
            }
            if (kingdom != nullptr) delete kingdom;
            kingdom = new ThroneInheritance (arg[0], &builder);
            output.push_back("null");
        } else if (cmd == "birth") {
            if (arg.size() < 2) {  
                std::cout << "Ошибка: нужны родитель и ребёнок!\n";
                continue;
            }
            if (kingdom) {
                kingdom->birth(arg[0], arg[1]);
                output.push_back("null");
            }
        } else if (cmd == "death") {
            if (arg.empty()) {  
                std::cout << "Ошибка: нет имени!\n";
                continue;
            }
            if (kingdom) {
                kingdom->death(arg[0]);
                output.push_back("null");
            }
        } else if (cmd == "getInheritanceOrder") {
            if (kingdom) {
                std::vector<std::string> order = kingdom->getInheritanceOrder();
                // Форматируем результат как массив строк
                std::string formatted = "[";
                for (size_t j = 0; j < order.size(); j++) {
                    formatted += "\"" + order[j] + "\"";
                    if (j < order.size() - 1) formatted += ", ";
                }
                formatted += "]";
                output.push_back(formatted);
            }
        }
    }
    
    // Выводим результат
    std::cout << "\nВывод:\n[";
    for (size_t i = 0; i < output.size(); i++) {
        std::cout << output[i];
        if (i < output.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";
    
    if (kingdom) delete kingdom;
    return 0;
}