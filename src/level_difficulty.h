#pragma once

#include <vector>

class LevelDifficulty {
public:
    LevelDifficulty();
    LevelDifficulty(int enemy_rank, const std::vector<int>& weights);
    int GetEnemyRank() const;
    const std::vector<int>& GetStatusWeights() const;

private:
    int enemy_rank_;
    std::vector<int> status_weights_;
};