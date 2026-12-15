//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TDIRECTORY_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TDIRECTORY_H
#include <string>

#include "DataStructures/TLinkedList.hpp"
#include "TEmployee.h"

// Owns every employee. The master list deletes the employees, the master array only borrows them.
class TDirectory {
public:
    TDirectory() = default;
    ~TDirectory();

    TDirectory(const TDirectory&) = delete;
    TDirectory& operator=(const TDirectory&) = delete;

    void Load(); // Reads all names from file into the master list and master array

    TLinkedList<TEmployee>* GetList();
    TEmployee** GetArray() const;
    int GetCount() const;

private:
    bool OnNameRead(int aIndex, int aTotalCount, const std::string& aFirstName, const std::string& aLastName);

    TLinkedList<TEmployee> list{true};
    TEmployee** array = nullptr;
    int capacity = 0;
    int count = 0;
};

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TDIRECTORY_H
