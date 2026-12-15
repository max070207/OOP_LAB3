#include "victory_condition.h"

bool VictoryCondition::IsLevelCompleted(const GameWorld& world) const {
    return world.GetRegistry().CountAliveRobots(Team::kEnemies) == 0 && !world.HasActiveFactories();
}

bool VictoryCondition::IsPlayerDefeated(const GameWorld& world) const {
    return !world.GetPlayer().IsAlive();
}