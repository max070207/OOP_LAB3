#include "game_snapshot.h"
#include "game_world.h"
#include "field.h"
#include "cell.h"
#include "robot_factory.h"
#include "random_generator.h"
#include <stdexcept>
#include <set>

GameSnapshot SnapshotMaker::Create(const GameWorld& world, int level_number, const std::string& mode) {
    if (level_number < 1 || mode.empty()) throw std::invalid_argument("Invalid snapshot metadata.");
    GameSnapshot result;
    result.mode = mode;
    result.level_number = level_number;
    const Field& field = world.GetField();
    result.width = field.GetWidth();
    result.height = field.GetHeight();
    result.cells.reserve(static_cast<std::size_t>(result.width * result.height));
    for (int row = 0; row < result.height; ++row) {
        for (int col = 0; col < result.width; ++col) {
            Cell cell = field.GetCell(Position(row, col));
            result.cells.push_back({cell.GetTerrainType(), cell.GetStatusTypes()});
        }
    }
    const RobotRegistry& registry = world.GetRegistry();
    bool found_player = false;
    for (std::size_t i = 0; i < registry.GetRobotCount(); ++i) {
        const Robot& robot = registry.GetRobotAt(i);
        if (!robot.IsAlive()) continue;
        if (&robot == &world.GetPlayer()) { result.player_index = result.robots.size(); found_player = true; }
        result.robots.push_back({robot.GetState(), registry.GetPositionAt(i)});
    }
    if (!found_player || result.robots.empty() || result.robots[result.player_index].state.team != Team::kAllies) {
        throw std::logic_error("Player is missing from snapshot.");
    }
    for (const RobotFactory& factory : world.GetFactories()) {
        result.factories.push_back({factory.GetRobotTemplate().GetState(), factory.GetTopLeft(),
            factory.GetInterval(), factory.GetRemainingTurns(), factory.GetRobotsLeft()});
    }
    return result;
}

GameWorld SnapshotRestorer::Restore(const GameSnapshot& snapshot, RandomGenerator& random) {
    if (snapshot.version != 2 || snapshot.mode.empty() || snapshot.level_number < 1 ||
        snapshot.width < 5 || snapshot.width > 50 || snapshot.height < 5 || snapshot.height > 50 ||
        snapshot.cells.size() != static_cast<std::size_t>(snapshot.width * snapshot.height) ||
        snapshot.robots.empty() || snapshot.player_index >= snapshot.robots.size()) {
        throw std::invalid_argument("Invalid game snapshot.");
    }
    std::set<std::pair<int, int>> occupied;
    for (const RobotSnapshot& robot : snapshot.robots) {
        const int row = robot.position.GetRow();
        const int col = robot.position.GetColumn();
        if (row < 0 || row >= snapshot.height || col < 0 || col >= snapshot.width ||
            !occupied.emplace(row, col).second) {
            throw std::invalid_argument("Invalid or duplicate robot position in snapshot.");
        }
    }
    for (const CellSnapshot& cell : snapshot.cells) {
        if (static_cast<int>(cell.terrain) < 0 || static_cast<int>(cell.terrain) > 3) {
            throw std::invalid_argument("Invalid terrain type in snapshot.");
        }
        for (StatusType status : cell.statuses) {
            if (static_cast<int>(status) < 0 || static_cast<int>(status) > 3) {
                throw std::invalid_argument("Invalid cell status in snapshot.");
            }
        }
    }
    Field field(snapshot.width, snapshot.height);
    std::size_t index = 0;
    for (int row = 0; row < snapshot.height; ++row) {
        for (int col = 0; col < snapshot.width; ++col, ++index) {
            const CellSnapshot& saved = snapshot.cells[index];
            Cell cell(saved.terrain);
            for (StatusType status : saved.statuses) cell.AddStatus(status);
            field.SetCell(Position(row, col), cell);
        }
    }
    const RobotSnapshot& player = snapshot.robots[snapshot.player_index];
    if (player.state.team != Team::kAllies || player.state.health.current <= 0) throw std::invalid_argument("Snapshot player has invalid team.");
    GameWorld world(std::move(field), Robot(player.state), player.position, random);
    for (std::size_t i = 0; i < snapshot.robots.size(); ++i) {
        if (i == snapshot.player_index) continue;
        const RobotSnapshot& saved = snapshot.robots[i];
        world.PlaceRobot(Robot(saved.state), saved.position);
    }
    for (const FactorySnapshot& saved : snapshot.factories) {
        if (saved.interval < 1 || saved.remaining_turns < 0 || saved.remaining_turns > saved.interval ||
            saved.robots_left < 0 || saved.top_left.GetRow() < 0 || saved.top_left.GetColumn() < 0 ||
            saved.top_left.GetRow() >= snapshot.height || saved.top_left.GetColumn() >= snapshot.width) {
            throw std::invalid_argument("Invalid factory data in snapshot.");
        }
        world.AddFactory(RobotFactory(saved.top_left, Robot(saved.robot_template),
            saved.interval, saved.remaining_turns, saved.robots_left));
    }
    return world;
}
