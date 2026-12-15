#pragma once

#include <random>
#include <vector>
#include <string>

class RandomGenerator {
public:
    RandomGenerator(unsigned int seed);
    RandomGenerator(const RandomGenerator& other) = delete;
    RandomGenerator& operator=(const RandomGenerator& other) = delete;
    int NextInt(int min, int max);
    int NextIndex(int count);
    int NextWeightedIndex(const std::vector<int>& weights);
    std::string SaveState() const;
    void RestoreState(const std::string& state);

private:
    std::mt19937 engine_;
};