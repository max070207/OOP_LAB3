#include "level_difficulty.h"

#include <stdexcept>

LevelDifficulty::LevelDifficulty() : LevelDifficulty(1, {80, 15, 5}) {}

LevelDifficulty::LevelDifficulty(int enemy_rank, const std::vector<int>& weights) : enemy_rank_(enemy_rank), status_weights_(weights) {
    if (enemy_rank < 1) {
        throw std::invalid_argument("Enemy rank must be at least 1.");
    }
    if (weights.size() != 3) {
        throw std::invalid_argument("Status weights vector must have exactly 3 elements.");
    }
    if (weights[0] < 0 || weights[1] < 0 || weights[2] < 0 || (weights[0] == 0 && weights[1] == 0 && weights[2] == 0)) {
        throw std::invalid_argument("Status weights must be non-negative and have a non-zero sum.");
    }
}

int LevelDifficulty::GetEnemyRank() const {
    return enemy_rank_;
}

const std::vector<int>& LevelDifficulty::GetStatusWeights() const {
    return status_weights_;
}