#pragma once

#include "ability_factory.h"
#include "robot.h"

class CommandSource;
class GameView;

class PlayerProgression {
public:
    PlayerProgression(CommandSource& input, GameView& view);

    void ChooseStartingAbility(Robot& player);
    void ResolveRankUps(Robot& player);

private:
    CommandSource& input_;
    GameView& view_;
    AbilityFactory ability_factory_;
};