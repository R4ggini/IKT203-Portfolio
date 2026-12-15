//
// Created by Lande on 15.12.2026.
//

#include "TDirectory.h"

#include "StructureReader.h"

TDirectory::~TDirectory() {
    delete[] array; // Employees themselves are deleted by the owning list
}

void TDirectory::Load() {
    ReadNamesFromFile(this, &TDirectory::OnNameRead);
}

TLinkedList<TEmployee>* TDirectory::GetList() {
    return &list;
}

TEmployee** TDirectory::GetArray() const {
    return array;
}

int TDirectory::GetCount() const {
    return count;
}

bool TDirectory::OnNameRead(const int aIndex, const int aTotalCount,
                            const std::string& aFirstName, const std::string& aLastName) {
    if (array == nullptr) {
        capacity = aTotalCount;
        array = new TEmployee*[capacity]{};
    }

    if (count >= capacity) return false; // Ensures OoB memory wont be used

    auto newEmployee = new TEmployee(aFirstName, aLastName);
    list.Append(newEmployee);
    array[count++] = newEmployee;
    return true;
}
