#include "level_description.h"
#include "level_loader.h"

#include <stdexcept>
#include <string>

LevelLoader::LevelLoader(RandomGenerator& random, const Robot& enemy, const Robot& ally, int factory_interval, int factory_robot_limit) : random_(random), enemy_template_(enemy), ally_template_(ally), factory_interval_(factory_interval), factory_robot_limit_(factory_robot_limit) {}

GameWorld LevelLoader::Load(const LevelDescription& level, const Robot& player) const {
    std::vector<std::string> rows = level.GetRows();
    if (rows.empty()) {
        throw std::invalid_argument("Rows are empty.");
    }
    int height = static_cast<int>(rows.size());
    int width = static_cast<int>(rows.front().size());
    for (const std::string& row : rows) {
        if (static_cast<int>(row.size()) != width) {
            throw std::invalid_argument("Row is not equal to string len.");
        }
    }
    Field field{width, height};
    int player_count = 0;
    Position player_position{0, 0};
    for (int row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            const char symbol = rows[row][column];
            const Position position{row, column};
            if (symbol == '@') {
                ++player_count;
                player_position = position;
            }
            field.SetTerrain(position, GetTerrain(symbol));
        }
    }
    if (player_count != 1) {
        throw std::invalid_argument("There must be exactly one player.");
    }
    FieldStatusGenerator{random_}.Generate(field, level.GetDifficulty().GetStatusWeights());
    Robot enemy = enemy_template_;
    enemy.PromoteTo(level.GetDifficulty().GetEnemyRank());
    GameWorld world{field, player, player_position, random_};
    for (int row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            const char symbol = rows[row][column];
            const Position position{row, column};
            if (symbol == 'E') {
                world.PlaceEnemy(enemy, position);
            } else if (symbol == 'A') {
                world.PlaceRobot(ally_template_, position);
            }
        }
    }
    PlaceFactories(rows, world, enemy);
    return world;
}

TerrainType LevelLoader::GetTerrain(char symbol) const {
    TerrainType terrain = TerrainType::kFloor;
    switch (symbol) {
        case '.':
            terrain = TerrainType::kFloor;
            break;
        case '=':
            terrain = TerrainType::kHeavyTerrain;
            break;
        case '#':
            terrain = TerrainType::kWall;
            break;
        case 'F':
        case '@':
        case 'E':
        case 'A':
            terrain = TerrainType::kFloor;
            break;
        default:
            throw std::invalid_argument(std::string("Unknown level symbol: ") + symbol);
    }
    return terrain;
}

void LevelLoader::PlaceFactories(const std::vector<std::string>& rows, GameWorld& world, const Robot& enemy) const {
    int height = static_cast<int>(rows.size());
    int width = static_cast<int>(rows.front().size());
    int factory_cells = 0;
    int factory_count = 0;
    for (int row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            if (rows[row][column] != 'F') {
                continue;
            }
            ++factory_cells;
            bool is_top_left = (column == 0 || rows[row][column-1] != 'F') && (row == 0 || rows[row-1][column] != 'F');
            if (!is_top_left) {
                continue;
            }
            bool fits = row + 1 < height && column + 1 < width && rows[row][column] == 'F' && rows[row][column + 1] == 'F' && rows[row + 1][column] == 'F' && rows[row + 1][column + 1] == 'F';
            if (!fits) {
                throw std::invalid_argument("Factory doesn't fit here.");
            }
            world.AddFactory(RobotFactory{{row, column}, enemy, factory_interval_, factory_robot_limit_});
            ++factory_count;
        }
    }
    if (factory_cells != 4 * factory_count) {
        throw std::invalid_argument("Factory wasn't fully loaded.");
    }
}