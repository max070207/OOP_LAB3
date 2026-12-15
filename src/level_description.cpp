#include "level_description.h"

#include <stdexcept>

LevelDescription::LevelDescription(const std::vector<std::string>& rows, const LevelDifficulty& difficulty) : rows_(rows), difficulty_(difficulty) {
    if (rows.empty()) {
        throw std::invalid_argument("Rows cannot be empty.");
    }
}

const std::vector<std::string>& LevelDescription::GetRows() const {
    return rows_;
}

const LevelDifficulty& LevelDescription::GetDifficulty() const {
    return difficulty_;
}