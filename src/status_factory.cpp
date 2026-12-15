#include "status_factory.h"
#include "slow_status.h"
#include "burning_status.h"
#include "shield_status.h"
#include "overload_status.h"

#include <stdexcept>

const int kSlowTurns = 1;
const int kBurningTurns = 3;
const int kBurningDamage = 5;
const int kShieldAmount = 20;

std::unique_ptr<Status> StatusFactory::Create(StatusType type) const {
    switch (type) {
        case StatusType::kSlow:
            return std::make_unique<SlowStatus>(kSlowTurns);
        case StatusType::kBurning:
            return std::make_unique<BurningStatus>(kBurningTurns, kBurningDamage);
        case StatusType::kShield:
            return std::make_unique<ShieldStatus>(kShieldAmount);
        case StatusType::kOverload:
            return std::make_unique<OverloadStatus>();
    }
    throw std::logic_error("Unknown status type.");
}