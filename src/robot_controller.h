#pragma once

#include "action.h"
#include "game_world.h"
#include "robot.h"

class RobotController {
public:
    virtual ~RobotController() = default;
    virtual Action ChooseAction(const Robot& robot, const GameWorld& world) = 0;
};