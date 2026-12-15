#pragma once

enum class ActionResultType {
    kMoved,
    kAttacked,
    kHealed,
    kBlocked,
    kNotEnoughMovementPoints,
    kNotEnoughEnergy,
    kMovementForbidden,
    kAbilityUsed,
    kAbilityInterrupted,
    kNoSuchAbility,
    kInvalidTarget,
};