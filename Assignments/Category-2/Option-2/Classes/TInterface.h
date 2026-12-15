//
// Created by Lande on 14.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_INTERFACE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_INTERFACE_H

#include "TDirectory.h"
#include "TEmployee.h"

// The interface only borrows its data, RunApp owns the directory and the alphabetical array
class TInterface {
public:
    TInterface(TDirectory* directory, TEmployee** alphabeticalArray);

    void Run();
private:
    static int ReadInt();
    static void PrintEmployee(const TEmployee* employee); // Prints one employee on one line

    void StartBinarySearch() const;
    void PrintEmployeeByIndex() const;
    void PrintLinkedList();     // Merge sorted: last name, first name
    void PrintArray() const;    // Quick sorted: department, last name, first name

    TDirectory* directory;
    TEmployee** alphabeticalArray; // Used for binary search
    int count;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_INTERFACE_H
