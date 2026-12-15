//
// Created by Lande on 14.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TVARIABLE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TVARIABLE_H
#include <string>


class TVariable {
    public:
    TVariable(std::string key, double value);

    std::string GetName() const;
    double GetValue() const;

    void SetValue(double value);

    bool operator<(const TVariable& var) const;

    bool operator<(const std::string &var) const; // To compare TVariable < string
private:
    std::string name;
    double value;
};

inline bool operator<(const std::string &var, const TVariable &obj) { // To compare string < TVariable
    return var < obj.GetName();
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TVARIABLE_H
