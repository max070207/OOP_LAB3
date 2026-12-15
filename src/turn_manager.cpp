#include "turn_manager.h"

#include <vector>

TurnManager::TurnManager(GameWorld& world, ActionExecutor& executor, RobotController& ai_controller) : world_(world), executor_(executor), ai_controller_(ai_controller) {}

void TurnManager::FinishTurn() {
    PlayComputerPhase();
    ApplyEndOfTurnEffects();
    world_.ProduceRobots();
    StartNextTurn();
}

void TurnManager::PlayComputerPhase() {
    std::vector<Robot*> robots = world_.GetAliveRobots();
    for (Robot* robot : robots) {
        if (robot == &world_.GetPlayer()) {
            continue;
        }
        if (!robot->IsAlive()) {
            continue;
        }
        PlayRobotTurn(*robot);
    }
}

void TurnManager::ApplyEndOfTurnEffects() {
    for (Robot* robot : world_.GetAliveRobots()) {
        robot->EndTurn();
    }
    world_.RemoveDeadRobots();
}

void TurnManager::StartNextTurn() {
    for (Robot* robot : world_.GetAliveRobots()) {
        robot->BeginTurn();
    }
}

void TurnManager::PlayRobotTurn(Robot& robot) {
    while (robot.IsAlive()) {
        Action action = ai_controller_.ChooseAction(robot, world_);
        if (action.GetType() == ActionType::kEndTurn) {
            return;
        }
        ActionResult result = executor_.Execute(robot, action);
        if (!result.IsSuccessful()) {
            return;
        }
    }
}