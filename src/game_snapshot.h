#pragma once

#include <cstddef>
#include <string>
#include <vector>
#include "robot.h"
#include "position.h"
#include "terrain_type.h"
#include "status_type.h"

class GameWorld;
class RandomGenerator;

class CellSnapshot {
public:
    TerrainType terrain;
    std::vector<StatusType> statuses;
};

class RobotSnapshot {
public:
    RobotState state;
    Position position;
};

class FactorySnapshot {
public:
    RobotState robot_template;
    Position top_left;
    int interval;
    int remaining_turns;
    int robots_left;
};

class GameSnapshot {
public:
    int version = 2;
    std::string mode;
    std::string random_state;
    int level_number = 1;
    int width = 0;
    int height = 0;
    std::vector<CellSnapshot> cells;
    std::vector<RobotSnapshot> robots;
    std::vector<FactorySnapshot> factories;
    std::size_t player_index = 0;
};

class SnapshotMaker {
public:
    GameSnapshot Create(const GameWorld& world, int level_number, const std::string& mode);
};

class SnapshotRestorer {
public:
    GameWorld Restore(const GameSnapshot& snapshot, RandomGenerator& random);
};
