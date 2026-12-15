#include "game_world.h"
#include "cell.h"

#include <stdexcept>

GameWorld::GameWorld(Field field, const Robot& player, Position player_position, RandomGenerator& random) : field_(field), registry_(), player_(nullptr), random_(random), cell_effects_(random, StatusFactory{}) {
    player_ = PlaceRobot(player, player_position);
}

const Field& GameWorld::GetField() const {
    return field_;
}

const RobotRegistry& GameWorld::GetRegistry() const {
    return registry_;
}

Robot& GameWorld::GetPlayer() {
    return *player_;
}

const Robot& GameWorld::GetPlayer() const {
    return *player_;
}

bool GameWorld::CanEnter(Position position) const {
    return field_.IsPassable(position) && !registry_.IsOccupied(position);
}

Robot* GameWorld::FindRobotAt(Position position) {
    return registry_.FindRobotAt(position);
}

Robot* GameWorld::PlaceRobot(const Robot& robot, Position position) {
    if (!CanEnter(position)) {
        throw std::invalid_argument("Cannot place robot at the specified position.");
    }
    return registry_.AddRobot(robot, position);
}

void GameWorld::MoveRobot(Robot& robot, Position new_position) {
    if (!CanEnter(new_position)) {
        throw std::invalid_argument("Cannot move robot to the specified position.");
    }
    registry_.MoveRobot(robot, new_position);
    cell_effects_.Apply(field_, new_position, robot);
}

void GameWorld::SetTerrain(Position position, TerrainType terrain_type) {
    if (registry_.IsOccupied(position) && !Cell(terrain_type).IsPassable()) {
        throw std::invalid_argument("Cannot set impassable terrain beneath a robot.");
    }
    field_.SetTerrain(position, terrain_type);
}

std::vector<Robot*> GameWorld::GetAliveRobots() {
    return registry_.GetAliveRobots();
}

void GameWorld::RemoveDeadRobots() {
    if (!player_->IsAlive()) {
        return;
    }
    registry_.RemoveDeadRobots();
}

void GameWorld::AddFactory(const RobotFactory& factory) {
    for (Position position : factory.GetOccupiedPositions()) {
        if (!CanEnter(position)) {
            throw std::invalid_argument("Cannot place factory at the specified position.");
        }
    }
    for (Position position : factory.GetOccupiedPositions()) {
        field_.SetTerrain(position, TerrainType::kFactoryBase);
    }
    factories_.push_back(factory);
}

void GameWorld::ProduceRobots() {
    for (RobotFactory& factory : factories_) {
        factory.AdvanceTurn();
        if (!factory.IsReady()) {
            continue;
        }
        for (Position position : factory.GetAdjacentPositions()) {
            if (CanEnter(position)) {
                PlaceEnemy(factory.Produce(), position);
                break;
            }
        }
    }
}

bool GameWorld::HasActiveFactories() const {
    for (const RobotFactory& factory : factories_) {
        if (factory.IsActive()) {
            return true;
        }
    }
    return false;
}

Robot* GameWorld::PlaceEnemy(const Robot& enemy_template, Position position) {
    Robot* enemy = PlaceRobot(enemy_template, position);
    const std::vector<AbilityType> abilities = {AbilityType::kHeal, AbilityType::kTeleport};
    int ability_index = random_.NextIndex(2);
    enemy->GetAbilities().Add(ability_factory_.Create(abilities[ability_index]));
    return enemy;
}
const std::vector<RobotFactory>& GameWorld::GetFactories() const {
    return factories_;
}
