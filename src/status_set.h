#pragma once

#include <memory>

#include "polymorphic_list.h"
#include "status.h"

class StatusSet {
public:
    void Add(std::unique_ptr<Status> status, Robot& target);
    bool BlocksMovement() const;
    bool InterruptsAbility();
    int AbsorbDamage(int damage);
    int GetAttackBonus() const;
    int OnTurnEnd();
    int Count() const;
    const Status& Get(int index) const;
    void Clear();

private:
    void RemoveExpired();

    PolymorphicList<Status> statuses_;
};