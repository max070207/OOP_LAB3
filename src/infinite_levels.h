#pragma once

#include "random_generator.h"
#include "random_level_generator.h"
#include "level_description.h"

class InfiniteLevels {
public:
    InfiniteLevels(RandomGenerator& generator);

    std::string GetName() const;
    bool HasLevel(int level_number) const;
    LevelDescription CreateLevel(int level_number);

private:
    RandomLevelGenerator generator_;
};