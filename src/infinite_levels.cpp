#include "infinite_levels.h"

#include <stdexcept>

InfiniteLevels::InfiniteLevels(RandomGenerator& generator) : generator_(generator) {}

std::string InfiniteLevels::GetName() const {
    return "Infinite";
}

bool InfiniteLevels::HasLevel(int level_number) const {
    return level_number >= 0;
}

LevelDescription InfiniteLevels::CreateLevel(int level_number) {
    if (!HasLevel(level_number)) {
        throw std::out_of_range("Level number is out of range.");
    }
    return generator_.Generate(level_number + 1);
}