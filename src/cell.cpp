#include "terrain_type.h"
#include "cell.h"

#include <stdexcept>

const int kFloorMovementCost = 1;
const int kHeavyTerrainMovementCost = 2;

Cell::Cell(TerrainType terrain_type) : terrain_type_(terrain_type), status_types_() {}

TerrainType Cell::GetTerrainType() const {
    return terrain_type_;
}

bool Cell::IsPassable() const {
    bool is_passable = false;
    switch (terrain_type_) {
        case TerrainType::kFloor:
            is_passable = true;
            break;
        case TerrainType::kHeavyTerrain:
            is_passable = true;
            break;
        case TerrainType::kWall:
            is_passable = false;
            break;
        case TerrainType::kFactoryBase:
            is_passable = false;
            break;
    }
    return is_passable;
}

int Cell::GetMovementCost() const {
    if (!IsPassable()) {
        throw std::logic_error("Cannot get movement cost for impassable terrain.");
    }
    switch (terrain_type_) {
        case TerrainType::kFloor:
            return kFloorMovementCost;
        case TerrainType::kHeavyTerrain:
            return kHeavyTerrainMovementCost;
        case TerrainType::kWall:
            break;
        case TerrainType::kFactoryBase:
            break;
    }
    throw std::logic_error("Unknown terrain type.");
}

void Cell::AddStatus(StatusType status) {
    if (!IsPassable() || static_cast<int>(status_types_.size()) >= 2) {
        throw std::invalid_argument("Can't add status to this cell.");
    }
    status_types_.push_back(status);
}

std::vector<StatusType> Cell::GetStatusTypes() const {
    return status_types_;
}

void Cell::RemoveStatusAt(int index) {
    if (index < 0 || index >= static_cast<int>(status_types_.size())) {
        throw std::invalid_argument("Invalid cell status index.");
    }
    status_types_.erase(status_types_.begin() + index);
}