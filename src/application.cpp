#include "application.h"

#include <random>
#include <exception>

#include "game.h"
#include "fixed_levels.h"
#include "random_levels.h"
#include "infinite_levels.h"
#include "control_config_loader.h"
#include "game_loader.h"

Application::Application(std::istream& input, std::ostream& output)
    : random_(std::random_device{}()),
      player_template_(Team::kAllies, 100, 20, 50, 3, 4, 100),
      enemy_template_(Team::kEnemies, 60, 10, 30, 2, 5, 100),
      ally_template_(Team::kAllies, 80, 15, 30, 2, 4, 100),
      level_loader_(random_, enemy_template_, ally_template_, 5, 3),
      view_(output),
      controls_loader_(),
      controls_(controls_loader_.Load("controls.txt")),
      input_(input, controls_),
      progression_(input_, view_),
      running_(true) {}

void Application::Run() {
    if (!controls_loader_.GetMessage().empty()) {
        view_.ShowMessage(controls_loader_.GetMessage());
    }
    ShowMainMenu();
}

void Application::ShowMainMenu() {
    const std::vector<std::string> options = {
        "New game", "Load game", "Exit"
    };
    while (running_) {
        view_.ShowMenu("Main menu", options);
        const int choice = input_.ReadChoice(static_cast<int>(options.size()));
        switch (choice) {
            case 0: StartNewGame(); break;
            case 1: LoadGame(); break;
            case 2: running_ = false; break;
            default: break;
        }
    }
}

void Application::StartNewGame() {
    const std::vector<std::string> options = {
        "Fixed levels", "Random levels (3)", "Infinite mode", "Back"
    };
    view_.ShowMenu("Choose game mode", options);
    switch (input_.ReadChoice(static_cast<int>(options.size()))) {
        case 0: StartFixedGame(); break;
        case 1: StartRandomGame(); break;
        case 2: StartInfiniteGame(); break;
        default: break;
    }
}

void Application::StartFixedGame() {
    try {
        FixedLevels strategy({"levels/level1.txt", "levels/level2.txt"});
        Game<FixedLevels> game(strategy, player_template_, level_loader_, random_, input_, view_, progression_);
        game.Run();
    } catch (const std::exception& error) {
        view_.ShowMessage(std::string("Cannot start fixed-level game: ") + error.what());
    }
}

void Application::StartRandomGame() {
    RandomLevels<3> strategy(random_);
    Game<RandomLevels<3>> game(strategy, player_template_, level_loader_, random_, input_, view_, progression_);
    game.Run();
}

void Application::StartInfiniteGame() {
    InfiniteLevels strategy(random_);
    Game<InfiniteLevels> game(strategy, player_template_, level_loader_, random_, input_, view_, progression_);
    game.Run();
}

void Application::LoadGame() {
    try {
        view_.ShowMessage("Enter save file path:");
        std::string path = input_.ReadLine("Save file path:");
        if (path.empty()) return;
        GameSnapshot snapshot = GameLoader().Load(path);
        if (snapshot.mode == "Fixed") {
            FixedLevels strategy({"levels/level1.txt", "levels/level2.txt"});
            Game<FixedLevels> game(strategy, player_template_, level_loader_, random_, input_, view_, progression_, snapshot);
            game.Run();
        } else if (snapshot.mode == "Random") {
            RandomLevels<3> strategy(random_);
            Game<RandomLevels<3>> game(strategy, player_template_, level_loader_, random_, input_, view_, progression_, snapshot);
            game.Run();
        } else if (snapshot.mode == "Infinite") {
            InfiniteLevels strategy(random_);
            Game<InfiniteLevels> game(strategy, player_template_, level_loader_, random_, input_, view_, progression_, snapshot);
            game.Run();
        } else {
            throw std::runtime_error("Unknown game mode in save file.");
        }
    } catch (const std::exception& error) {
        view_.ShowMessage(std::string("Cannot load game: ") + error.what());
    }
}
