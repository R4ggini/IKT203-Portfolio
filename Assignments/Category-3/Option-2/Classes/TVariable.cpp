//
// Created by Lande on 14.12.2026.
//

#include "TVariable.h"

TVariable::TVariable(std::string key, double value) : name(key), value(value) {}

std::string TVariable::GetName() const {
    return name;
}

double TVariable::GetValue() const {
    return value;
}

void TVariable::SetValue(double value) {
    this->value = value;
}

bool TVariable::operator<(const TVariable &var) const {
    if (this->name < var.name) {
        return true;
    }
    return false;
}

bool TVariable::operator<(const std::string &var) const {
    return this->name < var;
}
