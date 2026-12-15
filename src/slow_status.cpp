#include "slow_status.h"

#include <vector>

#include <stdexcept>

SlowStatus::SlowStatus(int turns) : turns_(turns) {
    if (turns <= 0) {
        throw std::invalid_argument("Turns must be positive.");
    }
}

StatusType SlowStatus::GetType() const {
    return StatusType::kSlow;
}

std::string SlowStatus::GetName() const {
    return "Slow";
}

int SlowStatus::GetMagnitude() const {
    return turns_;
}

std::vector<int> SlowStatus::GetParameters() const {
    return {turns_};
}

void SlowStatus::Absorb(const Status& other) {
    turns_ += other.GetMagnitude();
}

void SlowStatus::OnApply(Robot&) {}

bool SlowStatus::BlocksMovement() const {
    return turns_ > 0;
}

bool SlowStatus::InterruptsAbility() {
    return false;
}

int SlowStatus::AbsorbDamage(int damage) {
    return damage;
}

int SlowStatus::GetAttackBonus() const {
    return 0;
}

int SlowStatus::OnTurnEnd() {
    --turns_;
    return 0;
}

bool SlowStatus::IsExpired() const {
    return turns_ <= 0;
}

std::unique_ptr<Status> SlowStatus::Clone() const {
    return std::make_unique<SlowStatus>(*this);
}