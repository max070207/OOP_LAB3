#include "ai_controller.h"

#include <algorithm>
#include <iterator>
#include <vector>

const Direction kDirections[] = {Direction::kUp, Direction::kDown, Direction::kLeft, Direction::kRight};

AiController::AiController(RandomGenerator& random) : random_(random) {}

Action AiController::ChooseAction(const Robot& robot, const GameWorld& world) {
    if (WantsToHeal(robot)) {
        return Action(ActionType::kUseAbility, robot.GetAbilities().IndexOf(AbilityType::kHeal));
    }
    if (ChooseTeleportTarget(robot, world)) {
        const int teleport_index = robot.GetAbilities().IndexOf(AbilityType::kTeleport);
        const Ability& teleport = robot.GetAbilities().Get(teleport_index);
        const Position origin = world.GetRegistry().GetPosition(robot);
        const Robot* enemy = FindNearestHostile(robot, world);
        if (enemy != nullptr) {
            const Position enemy_position = world.GetRegistry().GetPosition(*enemy);
            Position target = origin;
            int best_distance = 0;
            bool found_target = false;
            for (int row = enemy_position.GetRow() - 1; row <= enemy_position.GetRow() + 1; ++row) {
                for (int column = enemy_position.GetColumn() - 1; column <= enemy_position.GetColumn() + 1; ++column) {
                    if (row == enemy_position.GetRow() && column == enemy_position.GetColumn()) {
                        continue;
                    }
                    Position candidate{row, column};
                    if (!teleport.CanUse(robot, candidate, world)) {
                        continue;
                    }
                    const int distance = origin.DistanceTo(candidate);
                    if (!found_target || distance < best_distance) {
                        target = candidate;
                        best_distance = distance;
                        found_target = true;
                    }
                }
            }
            if (found_target) {
                return Action(ActionType::kUseAbility, teleport_index, target);
            }
        }
    }
    Position origin = world.GetRegistry().GetPosition(robot);
    const Robot* hostile = FindNearestHostile(robot, world);
    if (hostile != nullptr) {
        Position target = world.GetRegistry().GetPosition(*hostile);
        Action step = ChooseStepToward(origin, target, world);
        if (step.GetType() != ActionType::kEndTurn) {
            return step;
        }
    }
    return ChooseRandomStep(origin, world);
}

const Robot* AiController::FindNearestHostile(const Robot& robot, const GameWorld& world) const {
    Position origin = world.GetRegistry().GetPosition(robot);
    int radius = robot.GetVisionRadius();
    const Robot* nearest = nullptr;
    int nearest_distance = 0;
    for (int row = origin.GetRow() - radius; row <= origin.GetRow() + radius; ++row) {
        for (int column = origin.GetColumn() - radius; column <= origin.GetColumn() + radius; ++column) {
            Position candidate{row, column};
            int distance = origin.DistanceTo(candidate);
            if (distance > radius) {
                continue;
            }
            const Robot* found = world.GetRegistry().FindRobotAt(candidate);
            if (found == nullptr || !robot.IsHostileTo(*found)) {
                continue;
            }
            if (nearest == nullptr || distance < nearest_distance) {
                nearest = found;
                nearest_distance = distance;
            }
        }
    }
    return nearest;
}

Action AiController::ChooseStepToward(Position origin, Position target, const GameWorld& world) const {
    Action best = Action(ActionType::kEndTurn);
    int best_distance = origin.DistanceTo(target);
    for (Direction direction : kDirections) {
        Position next = origin.Moved(direction);
        if (next.IsEqualTo(target)) {
            return Action(direction);
        }
        if (world.CanEnter(next) && next.DistanceTo(target) < best_distance) {
            best = Action(direction);
            best_distance = next.DistanceTo(target);
        }
    }
    return best;
}

Action AiController::ChooseRandomStep(Position origin, const GameWorld& world) {
    std::vector<Direction> usable;
    for (Direction direction : kDirections) {
        if (world.CanEnter(origin.Moved(direction))) {
            usable.push_back(direction);
        }
    }
    if (usable.empty()) {
        return Action(ActionType::kEndTurn);
    }
    return Action(usable[random_.NextIndex(static_cast<int>(usable.size()))]);
}

bool AiController::WantsToHeal(const Robot& robot) {
    if (!robot.GetAbilities().Has(AbilityType::kHeal)) {
        return false;
    }
    for (int i = 0; i < robot.GetAbilities().Count(); ++i) {
        if (robot.GetAbilities().Get(i).GetType() == AbilityType::kHeal) {
            const Ability& heal_ability = robot.GetAbilities().Get(i);
            if (robot.GetHealth().GetCurrent() < robot.GetHealth().GetMaximum() && robot.GetEnergy().GetCurrent() >= heal_ability.GetEnergyCost()) {
                return true;
            }
        }
    }
    return false;
}

bool AiController::ChooseTeleportTarget(const Robot& robot, const GameWorld& world) {
    if (!robot.GetAbilities().Has(AbilityType::kTeleport)) {
        return false;
    }
    for (int i = 0; i < robot.GetAbilities().Count(); ++i) {
        if (robot.GetAbilities().Get(i).GetType() == AbilityType::kTeleport) {
            const Ability& teleport_ability = robot.GetAbilities().Get(i);
            if (robot.GetEnergy().GetCurrent() < teleport_ability.GetEnergyCost()) {
                return false;
            }
            const Position origin = world.GetRegistry().GetPosition(robot);
            const Robot* nearest_enemy = nullptr;
            int enemy_distance = 0;
            const int vision_radius = robot.GetVisionRadius();
            for (int row = origin.GetRow() - vision_radius; row <= origin.GetRow() + vision_radius; ++row) {
                for (int column = origin.GetColumn() - vision_radius; column <= origin.GetColumn() + vision_radius; ++column) {
                    Position cell{row, column};
                    const int distance = origin.DistanceTo(cell);
                    if (distance > vision_radius) {
                        continue;
                    }
                    const Robot* found = world.GetRegistry().FindRobotAt(cell);
                    if (found != nullptr && robot.IsHostileTo(*found) &&
                        (nearest_enemy == nullptr || distance < enemy_distance)) {
                        nearest_enemy = found;
                        enemy_distance = distance;
                    }
                }
            }
            if (nearest_enemy == nullptr || enemy_distance <= 2) {
                return false;
            }
            const Position enemy_position = world.GetRegistry().GetPosition(*nearest_enemy);
            for (int row = enemy_position.GetRow() - 1; row <= enemy_position.GetRow() + 1; ++row) {
                for (int column = enemy_position.GetColumn() - 1; column <= enemy_position.GetColumn() + 1; ++column) {
                    if (row == enemy_position.GetRow() && column == enemy_position.GetColumn()) {
                        continue;
                    }
                    if (teleport_ability.CanUse(robot, Position{row, column}, world)) {
                        return true;
                    }
                }
            }
            return false;
        }
    }
    return false;
}