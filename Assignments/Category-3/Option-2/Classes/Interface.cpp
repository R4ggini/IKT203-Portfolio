//
// Created by Lande on 14.12.2026.
//

#include "Interface.h"

#include <cctype>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

//---------------------------------------
// The UI for this program was designed and constructed using AI
// and then revized and tested by hand to verify its functionality
//---------------------------------------

Interface::Interface(TSymbolTable<TVariable>* symbols) : symbols(symbols), calculator(symbols) {}

ETreeType Interface::ChooseTreeType() {
    std::cout << "Which tree should store the variables?" << std::endl
        << "1. Binary search tree (default)" << std::endl
        << "2. Red-black tree" << std::endl;

    std::string line;
    if (std::getline(std::cin, line) && line == "2") {
        std::cout << "Using: Red-black tree" << std::endl;
        return ETreeType::RedBlack;
    }
    std::cout << "Using: Binary search tree" << std::endl;
    return ETreeType::BinarySearch;
}

void Interface::Run() {
    std::string line;

    std::cout << "Commands: set <name> = <number>, calc <expression>, exit" << std::endl;

    while (std::cout << "> " && std::getline(std::cin, line)) {
        // Split into the command and the rest of the line
        std::istringstream input(line);
        std::string command;
        input >> command;
        std::string rest;
        std::getline(input, rest);

        if (command == "set") {
            HandleSet(rest);
        } else if (command == "calc") {
            HandleCalc(rest);
        } else if (command == "exit") {
            break;
        } else if (!command.empty()) {
            std::cout << "Unknown command: " << command << std::endl;
        }
    }
}

// Method for defining variables. Stored in the chosen symbol table.
void Interface::HandleSet(const std::string& rest) {
    std::istringstream input(rest);
    std::string name, equals;
    double value;

    if (!(input >> name >> equals >> value) || equals != "=") {
        std::cout << "Usage: set <name> = <number>" << std::endl;
        return;
    }

    // The tokenizer only reads names that start with a letter
    if (!std::isalpha(static_cast<unsigned char>(name[0]))) {
        std::cout << "A variable name must start with a letter" << std::endl;
        return;
    }

    // Update the variable if it exists, otherwise insert it
    TVariable* existing = symbols->Search(name);
    if (existing != nullptr) {
        existing->SetValue(value);
    } else {
        symbols->Insert(new TVariable(name, value));
    }
    std::cout << name << " = " << value << std::endl;
}

// Only prints, the calculating is done by TCalculator
void Interface::HandleCalc(const std::string& rest) {
    try {
        double result = calculator.Evaluate(rest); // Evaluated first so nothing is printed on an error
        std::cout << "= " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
}
