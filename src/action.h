#pragma once

#include "direction.h"
#include "action_type.h"
#include "position.h"

class Action {
public:
    Action(Direction direction);
    Action(ActionType type);
    Action(ActionType type, int ability_index);
    Action(ActionType type, int ability_index, Position target);

    ActionType GetType() const;
    Direction GetDirection() const;
    int GetAbilityIndex() const;
    bool HasTarget() const;
    Position GetTarget() const;

private:
    Direction direction_;
    ActionType type_;
    int ability_index_;
    Position target_;
    bool has_target_;
};