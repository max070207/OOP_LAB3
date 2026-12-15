#pragma once

#include <vector>
#include <string>

#include "level_difficulty.h"

class LevelDescription {
public:
    LevelDescription(const std::vector<std::string>& rows, const LevelDifficulty& difficulty);
    const std::vector<std::string>& GetRows() const;
    const LevelDifficulty& GetDifficulty() const;
    
private:
    std::vector<std::string> rows_;
    LevelDifficulty difficulty_;
};