//
// Created by Lande on 30.11.2026.
//

#include "TEmployee.h"

#include <random>

TEmployee::TEmployee(const std::string &firstName, const std::string &lastName)
    : firstName(firstName), lastName(lastName) {
    // One engine shared by every employee, seeded once
    static std::mt19937 engine(std::random_device{}());
    std::uniform_int_distribution<int> dept(Finance, IT);
    this->department = static_cast<EDepartment>(dept(engine)); // Sets a random dept
}

EDepartment TEmployee::GetDepartment() const {
    return department;
}

std::string TEmployee::GetFirstName() const {
    return firstName;
}

std::string TEmployee::GetLastName() const {
    return lastName;
}
