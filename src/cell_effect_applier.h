#pragma once

#include "random_generator.h"
#include "status_factory.h"
#include "field.h"
#include "status_type.h"

class CellEffectApplier {
public:
    CellEffectApplier(RandomGenerator& random, StatusFactory status_factory);

    void Apply(Field& field, Position position, Robot& robot);

private:
    RandomGenerator& random_;
    StatusFactory status_factory_;
};