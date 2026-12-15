//
// Created by Lande on 14.12.2026.
//

#include "TInterface.h"

#include <iostream>
#include <limits>

#include "TEmployee.h"
#include "../Searches/BinarySearch.h"

TInterface::TInterface(TDirectory* directory, TEmployee** alphabeticalArray)
    : directory(directory), alphabeticalArray(alphabeticalArray), count(directory->GetCount()) {}

void TInterface::Run() {
    int input = 1;

    while (input != 0) {
        std::cout << "What do you want to do?:" << std::endl
            << "1. Search for an employee" << std::endl
            << "2. Print employee details" << std::endl
            << "3. Print linked list (last name, first name)" << std::endl
            << "4. Print array (department, last name, first name)" << std::endl
            << "0. Exit" << std::endl;

        input = ReadInt();

        switch (input) {
            case 0:
                return;
            case 1:
                StartBinarySearch();
                break;
            case 2:
                PrintEmployeeByIndex();
                break;
            case 3:
                PrintLinkedList();
                break;
            case 4:
                PrintArray();
                break;
            default:
                std::cout << "Invalid option" << std::endl;
                break;
        }
    }
}

void TInterface::PrintEmployee(const TEmployee* employee) {
    std::cout << employee->GetLastName() << ", "
        << employee->GetFirstName() << ", "
        << EDepartmentToString(employee->GetDepartment()) << std::endl;
}

void TInterface::StartBinarySearch() const {
    std::string firstName, lastName;

    std::cout << "Enter last name:" << std::endl;
    std::cin >> lastName;

    std::cout << "Enter first name:" << std::endl;
    std::cin >> firstName;

    auto* searchParam = new TEmployee(firstName, lastName);

    int result = BinarySearch(alphabeticalArray, searchParam, count);

    delete searchParam;

    if (result == -1) std::cout << "Not found" << std::endl;
    else {
        std::cout << "Found at index " << result << std::endl;
        PrintEmployee(alphabeticalArray[result]);
    }
    std::cout << std::endl;
}

void TInterface::PrintEmployeeByIndex() const {
    std::cout << "Which index do you wish to print?" << std::endl;

    int index = ReadInt();

    if (index < 0 || index >= count) {
        std::cout << "Invalid index" << std::endl;
        return;
    }

    PrintEmployee(alphabeticalArray[index]);
    std::cout << std::endl;
}

void TInterface::PrintLinkedList() {
    TLinkedList<TEmployee>* list = directory->GetList();

    for (TNode<TEmployee>* node = list->GetHead()->GetNext(); node != list->GetTail(); node = node->GetNext()) {
        PrintEmployee(node->GetData());
    }
    std::cout << std::endl;
}

void TInterface::PrintArray() const {
    TEmployee** array = directory->GetArray();

    for (int i = 0; i < count; i++) {
        PrintEmployee(array[i]);
    }
    std::cout << std::endl;
}

// Reads a number, asking again until a valid one is entered. Returns 0 (exit) at end of input.
int TInterface::ReadInt() {
    int value;
    while (!(std::cin >> value)) {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number: ";
    }
    return value;
}
