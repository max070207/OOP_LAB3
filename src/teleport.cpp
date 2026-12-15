#include "teleport.h"

#include <vector>
#include "game_world.h"
#include "robot.h"

#include <string>
#include <stdexcept>

const int kMinEnergyCost = 5;
const int kEnergyCostStep = 5;

Teleport::Teleport(int radius, int energy_cost) : radius_(radius), energy_cost_(energy_cost) {
    if (radius <= 0) {
        throw std::invalid_argument("Radius must be positive.");
    }
    if (energy_cost < kMinEnergyCost) {
        throw std::invalid_argument("Energy cost must be at least 5.");
    }
}

AbilityType Teleport::GetType() const {
    return AbilityType::kTeleport;
}

std::string Teleport::GetName() const {
    return "Teleport";
}

int Teleport::GetEnergyCost() const {
    return energy_cost_;
}

std::vector<int> Teleport::GetParameters() const {
    return {radius_, energy_cost_};
}

bool Teleport::NeedsTarget() const {
    return true;
}

bool Teleport::CanUse(const Robot& user, Position target, const GameWorld& world) const {
    Position center = world.GetRegistry().GetPosition(user);
    if ((center.ChebyshevDistanceTo(target) <= radius_) && world.CanEnter(target)) {
        return true;
    }
    return false;
}

int Teleport::Use(Robot& user, Position target, GameWorld& world) {
    world.MoveRobot(user, target);
    return 0;
}

std::string Teleport::GetUpgradeDescription() const {
    return "Energy cost -5";
}

bool Teleport::CanUpgrade() const {
    return energy_cost_ - kEnergyCostStep >= kMinEnergyCost;
}

void Teleport::Upgrade() {
    if (!CanUpgrade()) {
        throw std::logic_error("Energy cost is already at minimum.");
    }
    energy_cost_ -= kEnergyCostStep;
}

std::unique_ptr<Ability> Teleport::Clone() const {
    return std::make_unique<Teleport>(*this);
}