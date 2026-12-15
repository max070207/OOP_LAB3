#pragma once

#include "game_world.h"

class VictoryCondition {
public:
    bool IsLevelCompleted(const GameWorld& world) const;
    bool IsPlayerDefeated(const GameWorld& world) const;
};