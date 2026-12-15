#include "player_knowledge.h"

#include <stdexcept>

PlayerKnowledge::PlayerKnowledge(const GameWorld& world) : width_(world.GetField().GetWidth()), height_(world.GetField().GetHeight()), states_(world.GetField().GetHeight(), std::vector<CellVisibility>(world.GetField().GetWidth(), CellVisibility::kHidden)) {
    Update(world);
}

void PlayerKnowledge::Update(const GameWorld& world) {
    const Field& field = world.GetField();
    if (field.GetHeight() != height_ || field.GetWidth() != width_) {
        throw std::invalid_argument("Field doesn't match with original size.");
    }
    Position center = world.GetRegistry().GetPosition(world.GetPlayer());
    int radius = world.GetPlayer().GetVisionRadius();
    for (int row = 0; row < height_; ++row) {
        for (int column = 0; column < width_; ++column) {
            Position position{row, column};
            CellVisibility previous = states_[row][column];
            if (center.DistanceTo(position) <= radius) {
                states_[row][column] = CellVisibility::kVisible;
            } else if (previous != CellVisibility::kHidden && !field.GetCell(position).IsPassable()) {
                states_[row][column] = CellVisibility::kRememberedWall;
            } else {
                states_[row][column] = CellVisibility::kHidden;
            }
        }
    }
}

CellVisibility PlayerKnowledge::GetVisibility(Position position) const {
    int row = position.GetRow();
    int column = position.GetColumn();
    if (!(column >= 0 && column < width_ && row >= 0 && row < height_)) {
        throw std::out_of_range("Row in column should be in field range.");
    }
    return states_[row][column];
}