//
// Created by Lande on 30.11.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_EDEPARTMENT_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_EDEPARTMENT_H

#include <string>


enum EDepartment {
    // If any departments are added to this enum, also add them to EDepartmentToString
    // and update the range in the TEmployee constructor
    Finance,
    HR,
    IT,
};

inline std::string EDepartmentToString(const EDepartment department) {
    switch (department) {
        case Finance: return("Finance");
        case HR: return("HR");
        case IT: return("IT");

        default: return(".Unknown"); // The . will make errors show before the successful sorts
    }
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_EDEPARTMENT_H