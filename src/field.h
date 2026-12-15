#pragma once

#include <vector>

#include "cell.h"
#include "position.h"
#include "terrain_type.h"

class Field {
public:
    Field(int width, int height);

    int GetWidth() const;
    int GetHeight() const;
    bool IsInside(Position position) const;
    Cell GetCell(Position position) const;
    bool IsPassable(Position position) const;
    void SetTerrain(Position position, TerrainType terrain_type);
    void SetCell(Position position, const Cell& cell);

private:
    int width_;
    int height_;
    std::vector<Cell> cells_;

    int GetCellIndex(Position position) const;
    bool IsSizeValid(int size) const;
};