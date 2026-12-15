#include "random_generator.h"

#include <stdexcept>
#include <sstream>

RandomGenerator::RandomGenerator(unsigned int seed) : engine_(seed) {}

int RandomGenerator::NextInt(int min, int max) {
    if (min > max) {
        throw std::invalid_argument("Min should not be greater than max.");
    }
    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(engine_);
}

int RandomGenerator::NextIndex(int count) {
    if (count <= 0) {
        throw std::invalid_argument("Count should be greater than zero.");
    }
    return NextInt(0, count - 1);
}

int RandomGenerator::NextWeightedIndex(const std::vector<int>& weights) {
    if (weights.empty()) {
        throw std::invalid_argument("Weights vector should not be empty.");
    }
    int total = 0;
    for (int weight : weights) {
        if (weight < 0) {
            throw std::invalid_argument("Weights should be non-negative.");
        }
        total += weight;
    }
    if (total == 0) {
        throw std::invalid_argument("Total weight should be greater than zero.");
    }
    std::discrete_distribution<int> distribution(weights.begin(), weights.end());
    return distribution(engine_);
}
std::string RandomGenerator::SaveState() const {
    std::ostringstream out;
    out << engine_;
    return out.str();
}

void RandomGenerator::RestoreState(const std::string& state) {
    std::istringstream in(state);
    std::mt19937 restored;
    if (!(in >> restored)) {
        throw std::invalid_argument("Invalid random generator state.");
    }
    in >> std::ws;
    if (!in.eof()) {
        throw std::invalid_argument("Unexpected data in random generator state.");
    }
    engine_ = restored;
}
