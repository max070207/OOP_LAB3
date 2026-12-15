#pragma once

#include "random_generator.h"
#include "position.h"
#include "robot_controller.h"
#include "direction.h"
#include "action.h"
#include "heal.h"

class AiController : public RobotController {
public:
    AiController(RandomGenerator& random);

    Action ChooseAction(const Robot& robot, const GameWorld& world) override;

private:
    RandomGenerator& random_;

    const Robot* FindNearestHostile(const Robot& robot, const GameWorld& world) const;
    Action ChooseStepToward(Position origin, Position target, const GameWorld& world) const;
    Action ChooseRandomStep(Position origin, const GameWorld& world);
    bool WantsToHeal(const Robot& robot);
    bool ChooseTeleportTarget(const Robot& robot, const GameWorld& world);
};