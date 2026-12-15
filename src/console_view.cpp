#include "console_view.h"

const std::string kColorReset = "\033[0m";
const std::string kColorEnemy = "\033[1;31m";
const std::string kColorImpassable = "\033[30;43m";
const std::string kColorStatus = "\033[37;45m";

ConsoleView::ConsoleView(std::ostream& output) : output_(output), view_mode_(ViewMode::kStandard) {}

void ConsoleView::ShowWorld(const GameWorld& world, const PlayerKnowledge& knowledge) {
    RenderMap(world, knowledge);
    RenderStatus(world);
}

void ConsoleView::RenderMap(const GameWorld& world, const PlayerKnowledge& knowledge) {
    const Field& field = world.GetField();
    output_ << "   ";
    for (int column = 0; column < field.GetWidth(); ++column) {
        output_ << (column / 10) % 10;
    }
    output_ << '\n' << "   ";
    for (int column = 0; column < field.GetWidth(); ++column) {
        output_ << column % 10;
    }
    output_ << '\n';
    for (int row = 0; row < field.GetHeight(); ++row) {
        if (row < 10) {
            output_ << ' ';
        }
        output_ << row << ' ';
        for (int column = 0; column < field.GetWidth(); ++column) {
            output_ << GetCellText(world, knowledge, Position{row, column});
        }
        output_ << '\n';
    }
}

void ConsoleView::ShowPrompt(const std::string& help) {
    output_ << "Command (" + help + "): " << std::flush;
}

void ConsoleView::ShowResult(const ActionResult& result) {
    std::string text = "?";
    switch (result.GetType()) {
        case ActionResultType::kMoved:
            text = "You moved.";
            break;
        case ActionResultType::kAttacked:
            if (result.IsTargetDefeated()) {
                text = "The target is destroyed.";
            } else {
                text = "You hit the target for ";
                text += std::to_string(result.GetAmount());
                text += " damage.";
            }
            break;
        case ActionResultType::kHealed:
            text = "You healed an ally for ";
            text += std::to_string(result.GetAmount());
            text += " hp.";
            break;
        case ActionResultType::kBlocked:
            text = "You can't go here.";
            break;
        case ActionResultType::kNotEnoughMovementPoints:
            text = "Not enough movement points.";
            break;
        case ActionResultType::kNotEnoughEnergy:
            text = "Not enough energy.";
            break;
        case ActionResultType::kMovementForbidden:
            text = "You are slowed and can't move.";
            break;
        case ActionResultType::kAbilityUsed:
            text = "Ability used, effect: ";
            text += std::to_string(result.GetAmount());
            text += ".";
            break;
        case ActionResultType::kAbilityInterrupted:
            text = "Overload: the ability did not activate.";
            break;
        case ActionResultType::kNoSuchAbility:
            text = "You have no such ability.";
            break;
        case ActionResultType::kInvalidTarget:
            text = "Invalid target for this ability.";
            break;
    }
    output_ << text << '\n';
}

void ConsoleView::ShowGameEnd(bool player_won) {
    if (player_won) {
        output_ << "Level completed! All enemies are destroyed." << '\n';
    } else {
        output_ << "Defeat! Your robot is destroyed." << '\n';
    }
}

void ConsoleView::ShowMenu(const std::string& title, const std::vector<std::string>& options) {
    output_ << title << '\n';
    for (size_t i = 0; i < options.size(); ++i) {
        output_ << i << ") " << options[i] << '\n';
    }
    output_ << "Choose an option (0-" << static_cast<int>(options.size()) - 1 << "): " << std::flush;
}

void ConsoleView::ShowMessage(const std::string& message) {
    output_ << message << '\n';
}

void ConsoleView::SwitchViewMode() {
    switch (view_mode_) {
        case ViewMode::kStandard:
            view_mode_ = ViewMode::kEnemies;
            break;
        case ViewMode::kEnemies:
            view_mode_ = ViewMode::kImpassable;
            break;
        case ViewMode::kImpassable:
            view_mode_ = ViewMode::kStatusCells;
            break;
        case ViewMode::kStatusCells:
            view_mode_ = ViewMode::kStandard;
            break;
    }
}

void ConsoleView::RenderStatus(const GameWorld& world) {
    const Robot& player = world.GetPlayer();
    output_ << "HP: " << FormatValue(player.GetHealth()) << " | Energy: " << FormatValue(player.GetEnergy()) << " | EXP: " << FormatValue(player.GetExperience()) << " | Moves: " << FormatValue(player.GetMovementPoints()) << " | Attack: " << player.GetAttack() << " | Rank: " << player.GetRank() << '\n';
    output_ << "Statuses: ";
    for (int i = 0; i < player.GetStatuses().Count(); ++i) {
        output_ << player.GetStatuses().Get(i).GetName() << " | ";
    }
    output_ << '\n';
    output_ << "Abilities:";
    const auto& abilities = player.GetAbilities();
    if (abilities.Count() == 0) {
        output_ << " none";
    } else {
        for (int i = 0; i < abilities.Count(); ++i) {
            const auto& ability = abilities.Get(i);
            output_ << "  " << i + 1 << ") " << ability.GetName() << " ("
                    << ability.GetEnergyCost() << " energy)";
        }
    }
    output_ << '\n';
    output_ << "View: " << GetViewModeName() << '\n';
    output_ << "Enemies left: " << world.GetRegistry().CountAliveRobots(Team::kEnemies) << '\n';
}

char ConsoleView::GetCellSymbol(Cell cell) const {
    char symbol = '!';
    switch (cell.GetTerrainType()) {
        case TerrainType::kFloor:
            symbol = '.';
            break;
        case TerrainType::kHeavyTerrain:
            symbol = '=';
            break;
        case TerrainType::kWall:
            symbol = '#';
            break;
        case TerrainType::kFactoryBase:
            symbol = 'F';
            break;
    }
    return symbol;
}

char ConsoleView::GetRobotSymbol(const Robot& robot, const Robot& player) const {
    if (&robot == &player) {
        return '@';
    }
    char symbol = '?';
    switch (robot.GetTeam()) {
        case Team::kAllies:
            symbol = 'A';
            break;
        case Team::kEnemies:
            symbol = 'E';
            break;
    }
    return symbol;
}

std::string ConsoleView::FormatValue(const BoundedValue& value) const {
    return std::to_string(value.GetCurrent()) + "/" + std::to_string(value.GetMaximum());
}

char ConsoleView::GetSymbolAt(const GameWorld& world, const PlayerKnowledge& knowledge, Position position) const {
    char symbol = '?';
    switch (knowledge.GetVisibility(position)) {
        case CellVisibility::kHidden:
            symbol = '?';
            break;
        case CellVisibility::kVisible: {
            const Robot* robot = world.GetRegistry().FindRobotAt(position);
            if (robot != nullptr) {
                symbol = GetRobotSymbol(*robot, world.GetPlayer());
            } else {
                symbol = GetCellSymbol(world.GetField().GetCell(position));
            }
            break;
        }
        case CellVisibility::kRememberedWall:
            symbol = GetCellSymbol(world.GetField().GetCell(position));
            break;
    }
    return symbol;
}

std::string ConsoleView::GetCellText(const GameWorld& world, const PlayerKnowledge& knowledge, Position position) const {
    char symbol = GetSymbolAt(world, knowledge, position);
    if (IsHighlighted(world, knowledge, position)) {
        return GetHighlightColor() + symbol + kColorReset;
    }
    return std::string(1, symbol);
}

bool ConsoleView::IsHighlighted(const GameWorld& world, const PlayerKnowledge& knowledge, Position position) const {
    CellVisibility visibility = knowledge.GetVisibility(position);
    switch (view_mode_) {
        case ViewMode::kEnemies: {
            if (visibility != CellVisibility::kVisible) {
                return false;
            }
            const Robot* robot = world.GetRegistry().FindRobotAt(position);
            return robot != nullptr && robot->GetTeam() != world.GetPlayer().GetTeam();
        }
        case ViewMode::kImpassable:
            return visibility == CellVisibility::kRememberedWall || (visibility == CellVisibility::kVisible && !world.GetField().GetCell(position).IsPassable());
        case ViewMode::kStatusCells:
            return visibility == CellVisibility::kVisible && !world.GetField().GetCell(position).GetStatusTypes().empty();
        case ViewMode::kStandard:
            return false;
        }
    return false;
}

std::string ConsoleView::GetHighlightColor() const {
    switch (view_mode_) {
        case ViewMode::kEnemies:
            return kColorEnemy;
        case ViewMode::kImpassable:
            return kColorImpassable;
        case ViewMode::kStandard:
            return kColorReset;
        case ViewMode::kStatusCells:
            return kColorStatus;
    }
    return kColorReset;
}

std::string ConsoleView::GetViewModeName() const {
    switch (view_mode_) {
        case ViewMode::kEnemies:
            return "Highlighting enemies.";
        case ViewMode::kImpassable:
            return "Highlighting impassable cells.";
        case ViewMode::kStandard:
            return "Highlighting as usual.";
        case ViewMode::kStatusCells:
            return "Highlighting cells with statuses.";
    }
    return "Highlighting as usual.";
}