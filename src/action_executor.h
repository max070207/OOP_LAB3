#pragma once

#include "action_result.h"
#include "robot.h"
#include "game_world.h"
#include "action.h"
#include "position.h"

class ActionExecutor {
public:
    ActionExecutor(GameWorld& world);

    ActionResult Execute(Robot& actor, Action action);

private:
    GameWorld& world_;

    ActionResult TryMove(Robot& actor, Position target);
    ActionResult Interact(Robot& actor, Robot& other);
    ActionResult UseAbility(Robot& actor, Action action);
    ActionResult Move(Robot& actor, Position target);
};