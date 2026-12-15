#pragma once

#include "robot.h"
#include "game_world.h"
#include "terrain_type.h"
#include "position.h"
#include "random_generator.h"
#include "field_status_generator.h"
#include "level_description.h"

#include <string>
#include <vector>

class LevelLoader {
public:
    LevelLoader(RandomGenerator& random, const Robot& enemy, const Robot& ally, int factory_interval, int factory_robot_limit);

    GameWorld Load(const LevelDescription& level, const Robot& player) const;

private:
    RandomGenerator& random_;
    Robot enemy_template_;
    Robot ally_template_;
    int factory_interval_;
    int factory_robot_limit_;

    TerrainType GetTerrain(char symbol) const;
    void PlaceFactories(const std::vector<std::string>& rows, GameWorld& world, const Robot& enemy) const;
};