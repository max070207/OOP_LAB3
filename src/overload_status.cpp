#include "overload_status.h"

#include <vector>

OverloadStatus::OverloadStatus(bool used) : used_(used) {}

StatusType OverloadStatus::GetType() const {
    return StatusType::kOverload;
}

std::string OverloadStatus::GetName() const {
    return "Overload";
}

int OverloadStatus::GetMagnitude() const {
    return 1;
}

std::vector<int> OverloadStatus::GetParameters() const {
    return {used_ ? 1 : 0};
}

void OverloadStatus::Absorb(const Status&) {}

void OverloadStatus::OnApply(Robot&) {}

bool OverloadStatus::BlocksMovement() const {
    return false;
}

bool OverloadStatus::InterruptsAbility() {
    if (!used_) {
        used_ = true;
        return true;
    }
    return false;
}

int OverloadStatus::AbsorbDamage(int damage) {
    return damage;
}

int OverloadStatus::GetAttackBonus() const {
    return 0;
}

int OverloadStatus::OnTurnEnd() {
    return 0;
}

bool OverloadStatus::IsExpired() const {
    return used_;
}

std::unique_ptr<Status> OverloadStatus::Clone() const {
    return std::make_unique<OverloadStatus>(*this);
}