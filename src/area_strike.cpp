#include "area_strike.h"

#include <vector>
#include "game_world.h"
#include "robot.h"

#include <stdexcept>
#include <string>

const int kMaxRadius = 3;
const int kRadiusAdd = 1;

AreaStrike::AreaStrike(int damage, int radius, int energy_cost) : damage_(damage), radius_(radius), energy_cost_(energy_cost) {
    if (damage <= 0) {
        throw std::invalid_argument("Damage must be positive.");
    }
    if (radius <= 0) {
        throw std::invalid_argument("Radius must be positive.");
    }
    if (energy_cost <= 0) {
        throw std::invalid_argument("Energy cost must be positive.");
    }
}

AbilityType AreaStrike::GetType() const {
    return AbilityType::kAreaStrike;
}

std::string AreaStrike::GetName() const {
    return "Area Strike";
}

int AreaStrike::GetEnergyCost() const {
    return energy_cost_;
}

std::vector<int> AreaStrike::GetParameters() const {
    return {damage_, radius_, energy_cost_};
}

bool AreaStrike::NeedsTarget() const {
    return false;
}

bool AreaStrike::CanUse(const Robot&, Position, const GameWorld&) const {
    return true;
}

int AreaStrike::Use(Robot& user, Position, GameWorld& world) {
    Position center = world.GetRegistry().GetPosition(user);
    int total_damage = 0;
    StatusFactory factory{};
    for (Robot* robot : world.GetAliveRobots()) {
        if (robot == &user) {
            continue;
        }
        Position robot_position = world.GetRegistry().GetPosition(*robot);
        if (center.ChebyshevDistanceTo(robot_position) <= radius_) {
            total_damage += robot->TakeDamage(damage_);
            if (robot->IsAlive()) {
                robot->AddStatus(factory.Create(StatusType::kOverload));
            }
        }
    }
    if (total_damage > 0) {
        user.GainExperience(total_damage);
    }
    return total_damage;
}

std::string AreaStrike::GetUpgradeDescription() const {
    return "Radius +1";
}

bool AreaStrike::CanUpgrade() const {
    return radius_ < kMaxRadius;
}

void AreaStrike::Upgrade() {
    if (!CanUpgrade()) {
        throw std::logic_error("Radius is already at maximum.");
    }
    radius_ += kRadiusAdd;
}

std::unique_ptr<Ability> AreaStrike::Clone() const {
    return std::make_unique<AreaStrike>(*this);
}