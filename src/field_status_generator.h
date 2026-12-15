#pragma once

#include "random_generator.h"
#include "field.h"

class FieldStatusGenerator {
public:
    FieldStatusGenerator(RandomGenerator& random);

    void Generate(Field& field, const std::vector<int>& weights);

private:
    RandomGenerator& random_;
};