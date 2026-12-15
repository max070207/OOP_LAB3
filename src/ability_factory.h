#pragma once

#include <memory>

#include "ability_type.h"
#include "ability.h"

class AbilityFactory {
public:
    std::unique_ptr<Ability> Create(AbilityType type) const;
};