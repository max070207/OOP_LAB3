#pragma once

#include <ostream>
#include <string>

#include "game_view.h"
#include "game_world.h"
#include "bounded_value.h"
#include "robot.h"
#include "cell.h"
#include "action_result_type.h"
#include "action_result.h"
#include "player_knowledge.h"
#include "cell_visibility.h"
#include "view_mode.h"

class ConsoleView : public GameView {
public:
    ConsoleView(std::ostream& output);

    void ShowWorld(const GameWorld& world, const PlayerKnowledge& knowledge) override;
    void ShowPrompt(const std::string& help) override;
    void ShowResult(const ActionResult& result) override;
    void ShowGameEnd(bool player_won) override;
    void ShowMenu(const std::string& title, const std::vector<std::string>& options) override;
    void ShowMessage(const std::string& message) override;
    void SwitchViewMode() override;

private:
    void RenderMap(const GameWorld& world, const PlayerKnowledge& knowledge);
    void RenderStatus(const GameWorld& world);
    char GetCellSymbol(Cell cell) const;
    char GetRobotSymbol(const Robot& robot, const Robot& player) const;
    std::string FormatValue(const BoundedValue& value) const;
    char GetSymbolAt(const GameWorld& world, const PlayerKnowledge& knowledge, Position position) const;
    std::string GetCellText(const GameWorld& world, const PlayerKnowledge& knowledge, Position position) const;
    bool IsHighlighted(const GameWorld& world, const PlayerKnowledge& knowledge, Position position) const;
    std::string GetHighlightColor() const;
    std::string GetViewModeName() const;

    std::ostream& output_;
    ViewMode view_mode_;
};