#pragma once

#include "terrain_type.h"
#include "status_type.h"

#include <vector>
#include <stdexcept>

class Cell {
public:
    Cell(TerrainType terrain_type);

    TerrainType GetTerrainType() const;
    bool IsPassable() const;
    int GetMovementCost() const;
    void AddStatus(StatusType status);
    std::vector<StatusType> GetStatusTypes() const;
    void RemoveStatusAt(int index);

private:
    TerrainType terrain_type_;
    std::vector<StatusType> status_types_;
};