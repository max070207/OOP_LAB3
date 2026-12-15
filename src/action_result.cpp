#include "action_result.h"

#include <stdexcept>

ActionResult::ActionResult(ActionResultType type, int amount, bool target_defeated) : type_(type), amount_(amount), target_defeated_(target_defeated) {
    if (amount < 0) {
        throw std::invalid_argument("Amount can't be negative.");
    }
    if (target_defeated && type != ActionResultType::kAttacked) {
        throw std::invalid_argument("Only an attack can defeat a target.");
    }
}

ActionResultType ActionResult::GetType() const {
    return type_;
}

int ActionResult::GetAmount() const {
    return amount_;
}

bool ActionResult::IsTargetDefeated() const {
    return target_defeated_;
}

bool ActionResult::IsSuccessful() const {
    bool is_successful = false;
    switch (type_) {
        case ActionResultType::kMoved:
            is_successful = true;
            break;
        case ActionResultType::kAttacked:
            is_successful = true;
            break;
        case ActionResultType::kHealed:
            is_successful = true;
            break;
        case ActionResultType::kBlocked:
            is_successful = false;
            break;
        case ActionResultType::kNotEnoughMovementPoints:
            is_successful = false;
            break;
        case ActionResultType::kNotEnoughEnergy:
            is_successful = false;
            break;
        case ActionResultType::kMovementForbidden:
            is_successful = false;
            break;
        case ActionResultType::kAbilityUsed:
            is_successful = true;
            break;
        case ActionResultType::kAbilityInterrupted:
            is_successful = false;
            break;
        case ActionResultType::kNoSuchAbility:
            is_successful = false;
            break;
        case ActionResultType::kInvalidTarget:
            is_successful = false;
            break;
    }
    return is_successful;
}