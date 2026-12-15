#include "fixed_levels.h"
#include "level_description.h"
#include "level_difficulty.h"

#include <fstream>
#include <stdexcept>

FixedLevels::FixedLevels(const std::vector<std::string>& level_paths) : level_paths_(level_paths) {
    if (level_paths.empty()) {
        throw std::invalid_argument("Level paths cannot be empty.");
    }
}

std::string FixedLevels::GetName() const {
    return "Fixed";
}

bool FixedLevels::HasLevel(int level_number) const {
    return level_number >= 0 && level_number < static_cast<int>(level_paths_.size());
}

LevelDescription FixedLevels::CreateLevel(int level_number) const {
    if (!HasLevel(level_number)) {
        throw std::out_of_range("Level number is out of range.");
    }
    const std::string& path = level_paths_[level_number];
    std::ifstream file(path);
    if (!file) {
        throw std::invalid_argument("Cannot open the level file: " + path);
    }
    std::vector<std::string> rows;
    std::string row;
    while (std::getline(file, row)) {
        if (!row.empty() && row.back() == '\r') {
            row.pop_back();
        }
        rows.push_back(row);
    }
    while (!rows.empty() && rows.back().empty()) {
        rows.pop_back();
    }
    return LevelDescription(rows, LevelDifficulty());
}