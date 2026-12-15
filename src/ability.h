#pragma once

#include <memory>
#include <string>
#include <vector>

#include "ability_type.h"
#include "position.h"

class Robot;
class GameWorld;

class Ability {
public:
    virtual ~Ability() = default;
    virtual AbilityType GetType() const = 0;
    virtual std::string GetName() const = 0;
    virtual int GetEnergyCost() const = 0;
    virtual std::vector<int> GetParameters() const = 0;
    virtual bool NeedsTarget() const = 0;
    virtual bool CanUse(const Robot& user, Position target, const GameWorld& world) const = 0;
    virtual int Use(Robot& user, Position target, GameWorld& world) = 0;
    virtual std::string GetUpgradeDescription() const = 0;
    virtual bool CanUpgrade() const = 0;
    virtual void Upgrade() = 0;
    virtual std::unique_ptr<Ability> Clone() const = 0; 
};