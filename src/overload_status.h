#pragma once

#include "status.h"

class OverloadStatus : public Status {
public:
    explicit OverloadStatus(bool used = false);
    StatusType GetType() const override;
    std::string GetName() const override;
    int GetMagnitude() const override;
    std::vector<int> GetParameters() const override;
    void Absorb(const Status&) override;
    void OnApply(Robot&) override;
    bool BlocksMovement() const override;
    bool InterruptsAbility() override;
    int AbsorbDamage(int damage) override;
    int GetAttackBonus() const override;
    int OnTurnEnd() override;
    bool IsExpired() const override;
    std::unique_ptr<Status> Clone() const override;

private:
    bool used_;
};