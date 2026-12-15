#pragma once

#include <vector>

#include "field.h"
#include "position.h"
#include "robot.h"
#include "robot_registry.h"
#include "terrain_type.h"
#include "robot_factory.h"
#include "random_generator.h"
#include "ability_factory.h"
#include "cell_effect_applier.h"

class GameWorld {
public:
    GameWorld(Field field, const Robot& player, Position player_position, RandomGenerator& random);

    const Field& GetField() const;
    const RobotRegistry& GetRegistry() const;
    const std::vector<RobotFactory>& GetFactories() const;
    Robot& GetPlayer();
    const Robot& GetPlayer() const;
    bool CanEnter(Position position) const;
    Robot* FindRobotAt(Position position);
    Robot* PlaceRobot(const Robot& robot, Position position);
    void MoveRobot(Robot& robot, Position new_position);
    void SetTerrain(Position position, TerrainType terrain_type);
    std::vector<Robot*> GetAliveRobots();
    void RemoveDeadRobots();
    void AddFactory(const RobotFactory& factory);
    void ProduceRobots();
    bool HasActiveFactories() const;
    Robot* PlaceEnemy(const Robot& enemy_template, Position position);

private:
    Field field_;
    RobotRegistry registry_;
    Robot* player_;
    std::vector<RobotFactory> factories_;
    RandomGenerator& random_;
    CellEffectApplier cell_effects_;
    AbilityFactory ability_factory_;
};