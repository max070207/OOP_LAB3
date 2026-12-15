#include "ranged_strike.h"

#include <vector>
#include "game_world.h"
#include "robot.h"

#include <string>
#include <stdexcept>

const int kDamageAdd = 10;

RangedStrike::RangedStrike(int damage, int range, int energy_cost) : damage_(damage), range_(range), energy_cost_(energy_cost) {
    if (damage <= 0) {
        throw std::invalid_argument("Damage must be positive.");
    }
    if (range <= 0) {
        throw std::invalid_argument("Range must be positive.");
    }
    if (energy_cost <= 0) {
        throw std::invalid_argument("Energy cost must be positive.");
    }
}

AbilityType RangedStrike::GetType() const {
    return AbilityType::kRangedStrike;
}

std::string RangedStrike::GetName() const {
    return "Ranged Strike";
}

int RangedStrike::GetEnergyCost() const {
    return energy_cost_;
}

std::vector<int> RangedStrike::GetParameters() const {
    return {damage_, range_, energy_cost_};
}

bool RangedStrike::NeedsTarget() const {
    return true;
}

bool RangedStrike::CanUse(const Robot& user, Position target, const GameWorld& world) const {
    Position center = world.GetRegistry().GetPosition(user);
    const Robot* target_robot = world.GetRegistry().FindRobotAt(target);
    if ((center.ChebyshevDistanceTo(target) <= range_) && target_robot != nullptr && target_robot != &user) {
        return true;
    }
    return false;
}

int RangedStrike::Use(Robot& user, Position target, GameWorld& world) {
    Robot* target_robot = world.FindRobotAt(target);
    StatusFactory factory{};
    if (target_robot == nullptr) {
        throw std::invalid_argument("No robot at target position.");
    }
    int damage_dealt = target_robot->TakeDamage(damage_);
    if (target_robot->IsAlive()) {
        target_robot->AddStatus(factory.Create(StatusType::kBurning));
    }
    user.GainExperience(damage_dealt);
    return damage_dealt;
}

std::string RangedStrike::GetUpgradeDescription() const {
    return "Damage +10";
}

bool RangedStrike::CanUpgrade() const {
    return true;
}

void RangedStrike::Upgrade() {
    damage_ += kDamageAdd;
}

std::unique_ptr<Ability> RangedStrike::Clone() const {
    return std::make_unique<RangedStrike>(*this);
}