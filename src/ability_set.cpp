#include "ability_set.h"

#include <stdexcept>

void AbilitySet::Add(std::unique_ptr<Ability> ability) {
    if (ability == nullptr) {
        throw std::invalid_argument("Ability cannot be null.");
    }
    if (Has(ability->GetType())) {
        throw std::invalid_argument("Ability of this type already exists in the set.");
    }
    abilities_.Add(std::move(ability));
}

bool AbilitySet::Has(AbilityType type) const {
    for (int i = 0; i < abilities_.Count(); ++i) {
        if (abilities_.Get(i).GetType() == type) {
            return true;
        }
    }
    return false;
}

int AbilitySet::Count() const {
    return abilities_.Count();
}

Ability& AbilitySet::Get(int index) {
    if (index < 0 || index >= abilities_.Count()) {
        throw std::out_of_range("Index is out of range.");
    }
    return abilities_.Get(index);
}

const Ability& AbilitySet::Get(int index) const {
    if (index < 0 || index >= abilities_.Count()) {
        throw std::out_of_range("Index is out of range.");
    }
    return abilities_.Get(index);
}

int AbilitySet::IndexOf(AbilityType ability_type) const {
    for (int i = 0; i < abilities_.Count(); ++i) {
        if (abilities_.Get(i).GetType() == ability_type) {
            return i;
        }
    }
    return -1;
}