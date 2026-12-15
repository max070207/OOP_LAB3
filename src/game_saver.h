#pragma once
#include <string>
#include "game_snapshot.h"

class GameSaver {
public:
    void Save(const GameSnapshot& snapshot, const std::string& path);
};
