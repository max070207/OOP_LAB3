#pragma once

#include "game_world.h"
#include "action_executor.h"
#include "robot_controller.h"

class TurnManager {
public:
    TurnManager(GameWorld& world, ActionExecutor& executor, RobotController& ai_controller);

    void FinishTurn();

private:
    GameWorld& world_;
    ActionExecutor& executor_;
    RobotController& ai_controller_;

    void PlayComputerPhase();
    void ApplyEndOfTurnEffects();
    void StartNextTurn();
    void PlayRobotTurn(Robot& robot);
};