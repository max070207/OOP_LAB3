#include "level_session.h"

LevelSession::LevelSession(GameWorld&& world, RandomGenerator& random) : world_(std::move(world)), executor_(world_), ai_controller_(random), turn_manager_(world_, executor_, ai_controller_), knowledge_(world_) {}

GameWorld& LevelSession::GetWorld() {
    return world_;
}

ActionExecutor& LevelSession::GetExecutor() {
    return executor_;
}

TurnManager& LevelSession::GetTurnManager() {
    return turn_manager_;
}

PlayerKnowledge& LevelSession::GetKnowledge() {
    return knowledge_;
}

bool LevelSession::IsCompleted() {
    return victory_condition_.IsLevelCompleted(world_);
}

bool LevelSession::IsDefeated() {
    return victory_condition_.IsPlayerDefeated(world_);
}