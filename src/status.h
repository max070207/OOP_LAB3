#pragma once

#include <memory>
#include <string>
#include <vector>

#include "status_type.h"

class Robot;

class Status {
public:
    virtual ~Status() = default;
    virtual StatusType GetType() const = 0;
    virtual std::string GetName() const = 0;
    virtual int GetMagnitude() const = 0;
    virtual std::vector<int> GetParameters() const = 0;
    virtual void Absorb(const Status& other) = 0;
    virtual void OnApply(Robot& target) = 0;
    virtual bool BlocksMovement() const = 0;
    virtual bool InterruptsAbility() = 0;
    virtual int AbsorbDamage(int damage) = 0;
    virtual int GetAttackBonus() const = 0;
    virtual int OnTurnEnd() = 0;
    virtual bool IsExpired() const = 0;
    virtual std::unique_ptr<Status> Clone() const = 0;
};