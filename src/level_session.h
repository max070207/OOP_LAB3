#pragma once

#include "game_world.h"
#include "action_executor.h"
#include "ai_controller.h"
#include "turn_manager.h"
#include "player_knowledge.h"
#include "victory_condition.h"
#include "random_generator.h"

class LevelSession {
public:
    LevelSession(GameWorld&& world, RandomGenerator& random);
    LevelSession(const LevelSession&) = delete;
    LevelSession& operator=(const LevelSession&) = delete;

    GameWorld& GetWorld();
    ActionExecutor& GetExecutor();
    TurnManager& GetTurnManager();
    PlayerKnowledge& GetKnowledge();
    bool IsCompleted();
    bool IsDefeated();

private:
    GameWorld world_;
    ActionExecutor executor_;
    AiController ai_controller_;
    TurnManager turn_manager_;
    PlayerKnowledge knowledge_;
    VictoryCondition victory_condition_;
};