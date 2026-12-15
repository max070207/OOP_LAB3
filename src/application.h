#pragma once

#include <iostream>
#include <string>
#include <vector>

#include "robot.h"
#include "random_generator.h"
#include "level_loader.h"
#include "console_view.h"
#include "keyboard_input.h"
#include "player_progression.h"
#include "control_config_loader.h"

class Application {
public:
    Application(std::istream& input, std::ostream& output);
    void Run();

private:
    RandomGenerator random_;
    Robot player_template_;
    Robot enemy_template_;
    Robot ally_template_;
    LevelLoader level_loader_;
    ConsoleView view_;
    ControlConfigLoader controls_loader_;
    ControlConfig controls_;
    KeyboardInput input_;
    PlayerProgression progression_;
    bool running_;

    void ShowMainMenu();
    void StartNewGame();
    void LoadGame();
    void StartFixedGame();
    void StartRandomGame();
    void StartInfiniteGame();
};
