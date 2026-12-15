#include "field.h"

#include <string>
#include <stdexcept>

const int kMinFieldSize = 5;
const int kMaxFieldSize = 50;

Field::Field(int width, int height) : width_(width), height_(height) {
    if (!IsSizeValid(width)) {
        throw std::invalid_argument("Width must be between " + std::to_string(kMinFieldSize) + " and " + std::to_string(kMaxFieldSize) + ".");
    }
    if (!IsSizeValid(height)) {
        throw std::invalid_argument("Height must be between " + std::to_string(kMinFieldSize) + " and " + std::to_string(kMaxFieldSize) + ".");
    }
    cells_ = std::vector<Cell>(width_ * height_, Cell(TerrainType::kFloor));
}

int Field::GetWidth() const {
    return width_;
}

int Field::GetHeight() const {
    return height_;
}

bool Field::IsInside(Position position) const {
    return position.GetRow() >= 0 && position.GetRow() < height_ &&
           position.GetColumn() >= 0 && position.GetColumn() < width_;
}

Cell Field::GetCell(Position position) const {
    return cells_[GetCellIndex(position)];
}

bool Field::IsPassable(Position position) const {
    return (IsInside(position) && GetCell(position).IsPassable());
}

void Field::SetTerrain(Position position, TerrainType terrain_type) {
    cells_[GetCellIndex(position)] = Cell(terrain_type);
}

void Field::SetCell(Position position, const Cell& cell) {
    cells_[GetCellIndex(position)] = cell;
}

int Field::GetCellIndex(Position position) const {
    if (!IsInside(position)) {
        throw std::out_of_range("Position is outside the field.");
    }
    return position.GetRow() * width_ + position.GetColumn();
}

bool Field::IsSizeValid(int size) const {
    return size >= kMinFieldSize && size <= kMaxFieldSize;
}