#pragma once

#include "status.h"

class SlowStatus : public Status {
public:
    SlowStatus(int turns);
    StatusType GetType() const override;
    std::string GetName() const override;
    int GetMagnitude() const override;
    std::vector<int> GetParameters() const override;
    void Absorb(const Status& other) override;
    void OnApply(Robot&) override;
    bool BlocksMovement() const override;
    bool InterruptsAbility() override;
    int AbsorbDamage(int damage) override;
    int GetAttackBonus() const override;
    int OnTurnEnd() override;
    bool IsExpired() const override;
    std::unique_ptr<Status> Clone() const override;

private:
    int turns_;
};