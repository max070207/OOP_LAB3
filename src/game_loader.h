#pragma once
#include <string>
#include "game_snapshot.h"

class GameLoader {
public:
    GameSnapshot Load(const std::string& path);
};
