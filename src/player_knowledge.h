#pragma once

#include "game_world.h"
#include "cell_visibility.h"
#include "position.h"

#include <vector>

class PlayerKnowledge {
public:
    PlayerKnowledge(const GameWorld& world);

    void Update(const GameWorld& world);
    CellVisibility GetVisibility(Position position) const;

private:
    int width_;
    int height_;
    std::vector<std::vector<CellVisibility>> states_;
};