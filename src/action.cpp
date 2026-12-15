#include "action.h"

#include <stdexcept>

Action::Action(Direction direction) : direction_(direction), type_(ActionType::kMove), ability_index_(0), target_(0, 0), has_target_(false) {}
Action::Action(ActionType type) : direction_(Direction::kUp), type_(type), ability_index_(0), target_(0, 0), has_target_(false) {
    if (type == ActionType::kMove || type == ActionType::kUseAbility) {
        throw std::invalid_argument("A move action needs a direction.");
    }
}
Action::Action(ActionType type, int ability_index) : direction_(Direction::kUp), type_(type), ability_index_(ability_index), target_(0, 0), has_target_(false) {
    if (type != ActionType::kUseAbility) {
        throw std::invalid_argument("Only a use ability action can have an ability index.");
    }
    if (ability_index < 0) {
        throw std::invalid_argument("Ability index cannot be negative.");
    }
}
Action::Action(ActionType type, int ability_index, Position target) : Action(type, ability_index) {
    target_ = target;
    has_target_ = true;
}

ActionType Action::GetType() const {
    return type_;
}

Direction Action::GetDirection() const {
    if (type_ != ActionType::kMove) {
        throw std::logic_error("Direction exists only for move actions.");
    }
    return direction_;
}

int Action::GetAbilityIndex() const {
    if (type_ != ActionType::kUseAbility) {
        throw std::logic_error("Ability index exists only for use ability actions.");
    }
    return ability_index_;
}

bool Action::HasTarget() const {
    return has_target_;
}

Position Action::GetTarget() const {
    if (!has_target_) {
        throw std::logic_error("Target exists only when an action has a target.");
    }
    return target_;
}