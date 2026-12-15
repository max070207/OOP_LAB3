#pragma once

#include <string>
#include <vector>

class GameWorld;
class PlayerKnowledge;
class ActionResult;

class GameView {
public:
    virtual ~GameView() = default;

    virtual void ShowWorld(const GameWorld&, const PlayerKnowledge&) = 0;
    virtual void ShowPrompt(const std::string& help) = 0;
    virtual void ShowResult(const ActionResult&) = 0;
    virtual void ShowGameEnd(bool player_won) = 0;
    virtual void ShowMenu(const std::string& title, const std::vector<std::string>& options) = 0;
    virtual void ShowMessage(const std::string& message) = 0;
    virtual void SwitchViewMode() = 0;
};