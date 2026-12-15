#pragma once

#include "action_result_type.h"

class ActionResult {
public:
    ActionResult(ActionResultType type, int amount, bool target_defeated);

    ActionResultType GetType() const;
    int GetAmount() const;
    bool IsTargetDefeated() const;
    bool IsSuccessful() const;

private:
    ActionResultType type_;
    int amount_;
    bool target_defeated_;
};