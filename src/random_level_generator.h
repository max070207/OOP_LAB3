#pragma once

#include "level_difficulty.h"
#include "level_description.h"
#include "position.h"

class RandomGenerator;

class RandomLevelGenerator {
public:
    RandomLevelGenerator(RandomGenerator& random);

    LevelDifficulty GetDifficulty(int level_number) const;
    LevelDescription Generate(int level_number);

private:
    RandomGenerator& random_;

    bool IsPassable(char symbol) const;
    std::vector<Position> FindCells(const std::vector<std::string>& grid, char symbol) const;
    Position TakeRandom(std::vector<Position>& cells);
    std::vector<std::vector<bool>> MarkReachable(const std::vector<std::string>& grid, Position start) const;
    int CountReachable(const std::vector<std::string>& grid, Position start) const;
    void RemoveUnreachable(std::vector<std::string>& grid, Position start) const;
    int CountPassable(const std::vector<std::string>& grid) const;
    std::vector<std::string> BuildGrid(int width, int height);
    bool TryPlaceFactory(std::vector<std::string>& grid, Position start);
};