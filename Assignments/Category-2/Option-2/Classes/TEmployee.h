//
// Created by Lande on 30.11.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TEMPLOYEE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TEMPLOYEE_H
#include <string>

#include "EDepartment.h"


class TEmployee {
public:
    TEmployee(const std::string &firstName, const std::string &lastName);

    std::string GetFirstName() const;
    std::string GetLastName() const;
    EDepartment GetDepartment() const;

    bool operator<(const TEmployee &e) const {
        if (this->lastName != e.lastName) {
            return this->lastName < e.lastName;
        }
        return this->firstName < e.firstName;
    }
private:
    std::string firstName;
    std::string lastName;
    EDepartment department;
};

// Multi-key comparison for the organizational chart: department, then last name, then first name
inline bool CompareByDepartment(const TEmployee* a, const TEmployee* b) {
    if (a->GetDepartment() != b->GetDepartment()) {
        return EDepartmentToString(a->GetDepartment()) < EDepartmentToString(b->GetDepartment());
    }
    return *a < *b; // Overloaded operator that compares on last name, then first name
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TEMPLOYEE_H
