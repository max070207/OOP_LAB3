#include "heal.h"

#include <vector>
#include "game_world.h"
#include "robot.h"

#include <string>
#include <stdexcept>

const int kHealAmountAdd = 15;

Heal::Heal(int amount, int energy_cost) : amount_(amount), energy_cost_(energy_cost) {
    if (amount <= 0) {
        throw std::invalid_argument("Heal amount must be positive.");
    }
    if (energy_cost <= 0) {
        throw std::invalid_argument("Energy cost must be positive.");
    }
}

AbilityType Heal::GetType() const {
    return AbilityType::kHeal;
}

std::string Heal::GetName() const {
    return "Heal";
}

int Heal::GetEnergyCost() const {
    return energy_cost_;
}

std::vector<int> Heal::GetParameters() const {
    return {amount_, energy_cost_};
}

bool Heal::NeedsTarget() const {
    return false;
}

bool Heal::CanUse(const Robot&, Position, const GameWorld&) const {
    return true;
}

int Heal::Use(Robot& user, Position, GameWorld&) {
    int healing_done = user.Heal(amount_);
    int overflow = amount_ - healing_done;
    if (overflow > 0) {
        user.AddStatus(std::make_unique<ShieldStatus>(overflow));
    }
    return healing_done;
}

std::string Heal::GetUpgradeDescription() const {
    return "Heal Amount +15";
}

bool Heal::CanUpgrade() const {
    return true;
}

void Heal::Upgrade() {
    amount_ += kHealAmountAdd;
}

std::unique_ptr<Ability> Heal::Clone() const {
    return std::make_unique<Heal>(*this);
}