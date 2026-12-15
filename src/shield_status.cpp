#include "shield_status.h"

#include <vector>

#include <stdexcept>

ShieldStatus::ShieldStatus(int amount) : amount_(amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Amount must be positive.");
    }
}

StatusType ShieldStatus::GetType() const {
    return StatusType::kShield;
}

std::string ShieldStatus::GetName() const {
    return "Shield";
}

int ShieldStatus::GetMagnitude() const {
    return amount_;
}

std::vector<int> ShieldStatus::GetParameters() const {
    return {amount_};
}

void ShieldStatus::Absorb(const Status& other) {
    amount_ += other.GetMagnitude();
}

void ShieldStatus::OnApply(Robot&) {}

bool ShieldStatus::BlocksMovement() const {
    return false;
}

bool ShieldStatus::InterruptsAbility() {
    return false;
}

int ShieldStatus::AbsorbDamage(int damage) {
    if (damage < amount_) {
        amount_ -= damage;
        return 0;
    } else {
        int passed = damage - amount_;
        amount_ = 0;
        return passed;
    }
}

int ShieldStatus::GetAttackBonus() const {
    return 0;
}

int ShieldStatus::OnTurnEnd() {
    return 0;
}

bool ShieldStatus::IsExpired() const {
    return amount_ <= 0;
}

std::unique_ptr<Status> ShieldStatus::Clone() const {
    return std::make_unique<ShieldStatus>(*this);
}