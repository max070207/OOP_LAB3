#pragma once

#include "random_generator.h"
#include "random_level_generator.h"
#include "level_description.h"

#include <stdexcept>

template <int LevelCount>
class RandomLevels {
    static_assert(LevelCount > 0, "A game needs at least one level.");

public:
    RandomLevels(RandomGenerator& generator) : generator_(generator) {}

    std::string GetName() const {
        return "Random";
    }

    bool HasLevel(int level_index) const {
        return level_index >= 0 && level_index < LevelCount;
    }

    LevelDescription CreateLevel(int level_index) {
        if (!HasLevel(level_index)) {
            throw std::out_of_range("Level index is out of range.");
        }
        return generator_.Generate(level_index + 1);
    }

private:
    RandomLevelGenerator generator_;
};