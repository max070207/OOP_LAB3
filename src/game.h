#pragma once

#include "robot.h"
#include "level_loader.h"
#include "random_generator.h"
#include "command_source.h"
#include "game_view.h"
#include "player_progression.h"
#include "game_outcome.h"
#include "level_session.h"
#include "game_snapshot.h"
#include "game_saver.h"
#include "game_loader.h"

#include <memory>
#include <string>

template <typename LevelStrategy> class Game {
public:
    Game(LevelStrategy strategy, const Robot& player, LevelLoader& loader, RandomGenerator& random, CommandSource& input, GameView& view, PlayerProgression& progression) : strategy_(strategy), player_(player), loader_(loader), random_(random), input_(input), view_(view), progression_(progression), level_number_(0), session_(), resumed_(false){}

    Game(LevelStrategy strategy, const Robot& player, LevelLoader& loader, RandomGenerator& random, CommandSource& input, GameView& view, PlayerProgression& progression, const GameSnapshot& snapshot) : strategy_(strategy), player_(player), loader_(loader), random_(random), input_(input), view_(view), progression_(progression), level_number_(snapshot.level_number - 1), session_(), resumed_(false) {
        GameWorld restored = SnapshotRestorer().Restore(snapshot, random_);
        player_ = restored.GetPlayer();
        session_ = std::make_unique<LevelSession>(std::move(restored), random_);
        if (!snapshot.random_state.empty()) random_.RestoreState(snapshot.random_state);
        resumed_ = true;
    }

    GameOutcome Run() {
        if (!resumed_) progression_.ChooseStartingAbility(player_);
        while (strategy_.HasLevel(level_number_)) {
            if (resumed_) { resumed_ = false; }
            else if (!StartLevel()) {
                return GameOutcome::kExitToMenu;
            }
            GameOutcome outcome = PlayLevel();
            if (outcome != GameOutcome::kLevelCompleted) {
                return outcome;
            }
            view_.ShowMessage("Level " + std::to_string(level_number_ + 1) + " completed!");
            player_ = session_->GetWorld().GetPlayer();
            player_.PrepareForNextLevel();
            ++level_number_;
        }
        view_.ShowGameEnd(true);
        return GameOutcome::kWon;
    }

private:
    LevelStrategy strategy_;
    Robot player_;
    LevelLoader& loader_;
    RandomGenerator& random_;
    CommandSource& input_;
    GameView& view_;
    PlayerProgression& progression_;
    int level_number_;
    std::unique_ptr<LevelSession> session_;
    bool resumed_;

    bool StartLevel() {
        try {
            LevelDescription level = strategy_.CreateLevel(level_number_);
            GameWorld world = loader_.Load(level, player_);
            session_ = std::make_unique<LevelSession>(std::move(world), random_);
        } catch (const std::exception& error) {
            view_.ShowMessage("Error loading level: " + std::string(error.what()));
            return false;
        }
        view_.ShowMessage("Level " + std::to_string(level_number_ + 1) + "...");
        return true;
    }

    GameOutcome PlayLevel() {
        ShowWorld();
        while (true) {
            view_.ShowPrompt(input_.GetHelp());
            Action action = input_.ReadAction();
            if (action.GetType() == ActionType::kQuit) {
                view_.ShowMessage("Returning to the main menu.");
                return GameOutcome::kExitToMenu;
            } else if (action.GetType() == ActionType::kSave) {
                try {
                    view_.ShowMessage("Enter save file path:");
                    std::string path = input_.ReadLine("Save file path:");
                    if (path.empty()) throw std::invalid_argument("Save path is empty.");
                    GameSnapshot snapshot = SnapshotMaker().Create(session_->GetWorld(), level_number_ + 1, strategy_.GetName());
                    snapshot.random_state = random_.SaveState();
                    GameSaver().Save(snapshot, path);
                    view_.ShowMessage("Game saved to " + path);
                } catch (const std::exception& error) {
                    view_.ShowMessage("Save failed: " + std::string(error.what()));
                }
            } else if (action.GetType() == ActionType::kSwitchView) {
                view_.SwitchViewMode();
                ShowWorld();
            } else if (action.GetType() == ActionType::kEndTurn) {
                session_->GetTurnManager().FinishTurn();
                ShowWorld();
            } else {
                Robot& player = session_->GetWorld().GetPlayer();
                ActionResult result = session_->GetExecutor().Execute(player, action);
                progression_.ResolveRankUps(player);
                ShowWorld();
                view_.ShowResult(result);
            }
            if (session_->IsCompleted()) {
                return GameOutcome::kLevelCompleted;
            }
            if (session_->IsDefeated()) {
                view_.ShowGameEnd(false);
                return GameOutcome::kLost;
            }
        }
    }

    void ShowWorld() {
        session_->GetKnowledge().Update(session_->GetWorld());
        view_.ShowWorld(session_->GetWorld(), session_->GetKnowledge());
    }
};