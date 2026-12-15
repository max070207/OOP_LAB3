#pragma once

#include "ability.h"
#include "shield_status.h"

class Heal : public Ability {
public:
    Heal(int amount, int energy_cost);
    AbilityType GetType() const override;
    std::string GetName() const override;
    int GetEnergyCost() const override;
    std::vector<int> GetParameters() const override;
    bool NeedsTarget() const override;
    bool CanUse(const Robot& user, Position target, const GameWorld& world) const override;
    int Use(Robot& user, Position target, GameWorld& world) override;
    std::string GetUpgradeDescription() const override;
    bool CanUpgrade() const override;
    void Upgrade() override;
    std::unique_ptr<Ability> Clone() const override;

private:
    int amount_;
    int energy_cost_;
};