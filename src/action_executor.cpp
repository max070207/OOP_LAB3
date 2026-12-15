#include "action_executor.h"

#include <stdexcept>

ActionExecutor::ActionExecutor(GameWorld& world) : world_(world) {}

ActionResult ActionExecutor::Execute(Robot& actor, Action action) {
    if (!actor.IsAlive()) {
        throw std::invalid_argument("Cannot execute an action for a dead robot");
    }
    switch (action.GetType()) {
        case ActionType::kMove:
            return Move(actor, world_.GetRegistry().GetPosition(actor).Moved(action.GetDirection()));
        case ActionType::kUseAbility:
            return UseAbility(actor, action);
        case ActionType::kEndTurn:
            break;
        case ActionType::kSwitchView:
            break;
        case ActionType::kQuit:
            break;
        case ActionType::kSave:
            break;
    }
    throw std::invalid_argument("ActionExecutor cannot handle this action type");
}

ActionResult ActionExecutor::TryMove(Robot& actor, Position target) {
    if (!actor.CanMove()) {
        return ActionResult(ActionResultType::kMovementForbidden, 0, false);
    }
    if (!world_.CanEnter(target)) {
        return ActionResult(ActionResultType::kBlocked, 0, false);
    }
    int cost = world_.GetField().GetCell(target).GetMovementCost();
    if (!actor.SpendMovementPoints(cost)) {
        return ActionResult(ActionResultType::kNotEnoughMovementPoints, 0, false);
    }
    world_.MoveRobot(actor, target);
    return ActionResult(ActionResultType::kMoved, 0, false);
}

ActionResult ActionExecutor::Interact(Robot& actor, Robot& other) {
    if (!actor.CanInteract()) {
        return ActionResult(ActionResultType::kNotEnoughEnergy, 0, false);
    }
    bool is_hostile = actor.IsHostileTo(other);
    int amount = actor.InteractWith(other);
    if (is_hostile) {
        return ActionResult(ActionResultType::kAttacked, amount, !other.IsAlive());
    }
    return ActionResult(ActionResultType::kHealed, amount, false);
}

ActionResult ActionExecutor::UseAbility(Robot& actor, Action action) {
    int ability_index = action.GetAbilityIndex();
    if (ability_index < 0 || ability_index >= actor.GetAbilities().Count()) {
        return ActionResult(ActionResultType::kNoSuchAbility, 0, false);
    }
    Ability& ability = actor.GetAbilities().Get(ability_index);
    int energy_cost = ability.GetEnergyCost();
    if (actor.GetEnergy().GetCurrent() < energy_cost) {
        return ActionResult(ActionResultType::kNotEnoughEnergy, 0, false);
    }
    if (ability.NeedsTarget() && !action.HasTarget()) {
        return ActionResult(ActionResultType::kInvalidTarget, 0, false);
    }
    Position target = action.HasTarget()
        ? action.GetTarget()
        : world_.GetRegistry().GetPosition(actor);
    if (!ability.CanUse(actor, target, world_)) {
        return ActionResult(ActionResultType::kInvalidTarget, 0, false);
    }
    if (!actor.TryStartAbility()) {
        return ActionResult(ActionResultType::kAbilityInterrupted, 0, false);
    }
    if (!actor.SpendEnergy(energy_cost)) {
        return ActionResult(ActionResultType::kNotEnoughEnergy, 0, false);
    }
    int amount = ability.Use(actor, target, world_);
    return ActionResult(ActionResultType::kAbilityUsed, amount, false);
}

ActionResult ActionExecutor::Move(Robot& actor, Position target) {
    Robot* other = world_.FindRobotAt(target);
    if (other != nullptr) {
        return Interact(actor, *other);
    }
    return TryMove(actor, target);
}