#include "burning_status.h"

#include <vector>

#include <stdexcept>

BurningStatus::BurningStatus(int turns, int damage_per_turn) : turns_(turns), damage_per_turn_(damage_per_turn) {
    if (damage_per_turn <= 0) {
        throw std::invalid_argument("Damage per turn must be positive.");
    }
    if (turns <= 0) {
        throw std::invalid_argument("Turns must be positive.");
    }
}

StatusType BurningStatus::GetType() const {
    return StatusType::kBurning;
}

std::string BurningStatus::GetName() const {
    return "Burning";
}

int BurningStatus::GetMagnitude() const {
    return turns_;
}

std::vector<int> BurningStatus::GetParameters() const {
    return {turns_, damage_per_turn_};
}

void BurningStatus::Absorb(const Status& other) {
    turns_ += other.GetMagnitude();
}

void BurningStatus::OnApply(Robot&) {}

bool BurningStatus::BlocksMovement() const {
    return false;
}

bool BurningStatus::InterruptsAbility() {
    return false;
}

int BurningStatus::AbsorbDamage(int damage) {
    return damage;
}

int BurningStatus::GetAttackBonus() const {
    return 0;
}

int BurningStatus::OnTurnEnd() {
    --turns_;
    return damage_per_turn_;
}

bool BurningStatus::IsExpired() const {
    return turns_ <= 0;
}

std::unique_ptr<Status> BurningStatus::Clone() const {
    return std::make_unique<BurningStatus>(*this);
}