#pragma once

#include <stdexcept>
#include <string>
#include <vector>

#include "level_description.h"

class FixedLevels {
public:
    FixedLevels(const std::vector<std::string>& level_paths);

    std::string GetName() const;
    bool HasLevel(int level_number) const;
    LevelDescription CreateLevel(int level_number) const;

private:
    std::vector<std::string> level_paths_;
};