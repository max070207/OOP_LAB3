#include "game_loader.h"
#include <fstream>
#include <stdexcept>
#include <limits>
#include <iomanip>

namespace {
int ReadInt(std::istream& in, int min, int max) {
    long long v;
    if (!(in >> v) || v < min || v > max) throw std::runtime_error("Invalid or truncated save file.");
    return static_cast<int>(v);
}
std::size_t ReadSize(std::istream& in, std::size_t max) {
    long long v;
    if (!(in >> v) || v < 0 || static_cast<unsigned long long>(v) > max)
        throw std::runtime_error("Invalid collection size in save file.");
    return static_cast<std::size_t>(v);
}
RobotState ReadRobot(std::istream& in) {
    RobotState r{};
    r.team = static_cast<Team>(ReadInt(in, 0, 1));
    r.health = {ReadInt(in, 1, 1000000), ReadInt(in, 0, 1000000)};
    r.energy = {ReadInt(in, 0, 1000000), ReadInt(in, 0, 1000000)};
    r.experience = {ReadInt(in, 0, 100000000), ReadInt(in, 0, 100000000)};
    r.movement_points = {ReadInt(in, 0, 1000000), ReadInt(in, 0, 1000000)};
    r.attack = ReadInt(in, 0, 1000000);
    r.vision_radius = ReadInt(in, 0, 1000);
    r.rank = ReadInt(in, 1, 100000);
    r.pending_rank_ups = ReadInt(in, 0, 100000);
    if (r.health.current > r.health.maximum || r.energy.current > r.energy.maximum ||
        r.experience.current > r.experience.maximum || r.movement_points.current > r.movement_points.maximum)
        throw std::runtime_error("Invalid bounded value in save file.");
    auto abilities = ReadSize(in, 100);
    for (std::size_t i=0;i<abilities;++i) {
        AbilityState a{}; a.type = static_cast<AbilityType>(ReadInt(in,0,3));
        auto n=ReadSize(in,16); for(std::size_t j=0;j<n;++j) a.parameters.push_back(ReadInt(in,-1000000,1000000));
        r.abilities.push_back(a);
    }
    auto statuses = ReadSize(in,100);
    for (std::size_t i=0;i<statuses;++i) {
        StatusState s{}; s.type = static_cast<StatusType>(ReadInt(in,0,3));
        auto n=ReadSize(in,16); for(std::size_t j=0;j<n;++j) s.parameters.push_back(ReadInt(in,-1000000,1000000));
        r.statuses.push_back(s);
    }
    return r;
}
}

GameSnapshot GameLoader::Load(const std::string& path) {
    if (path.empty()) throw std::invalid_argument("Save path is empty.");
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot open save file.");
    std::string magic; int version;
    if (!(in >> magic >> version) || magic != "ROBOT_GAME_SAVE") throw std::runtime_error("Not a robot game save.");
    GameSnapshot s; s.version=version;
    if (version != 2) throw std::runtime_error("Unsupported save version.");
    if (!(in >> std::quoted(s.mode) >> std::quoted(s.random_state)) || s.mode.empty()) throw std::runtime_error("Invalid game metadata.");
    if (s.random_state.size() > 10000) throw std::runtime_error("Random state is too large.");
    s.level_number=ReadInt(in,1,1000000); s.width=ReadInt(in,5,50); s.height=ReadInt(in,5,50);
    s.player_index=ReadSize(in,100000);
    auto cells=ReadSize(in,2500); s.cells.reserve(cells);
    for(std::size_t i=0;i<cells;++i) {
        CellSnapshot c{}; c.terrain=static_cast<TerrainType>(ReadInt(in,0,3));
        auto n=ReadSize(in,100); for(std::size_t j=0;j<n;++j)c.statuses.push_back(static_cast<StatusType>(ReadInt(in,0,3)));
        s.cells.push_back(c);
    }
    auto robots=ReadSize(in,100000); s.robots.reserve(robots);
    for(std::size_t i=0;i<robots;++i) {
        Position p(ReadInt(in,0,49),ReadInt(in,0,49)); s.robots.push_back({ReadRobot(in),p});
    }
    auto factories=ReadSize(in,10000); s.factories.reserve(factories);
    for(std::size_t i=0;i<factories;++i) {
        Position p(ReadInt(in,0,49),ReadInt(in,0,49)); int interval=ReadInt(in,1,100000);
        int remaining=ReadInt(in,0,100000); int left=ReadInt(in,0,100000);
        s.factories.push_back({ReadRobot(in),p,interval,remaining,left});
    }
    std::string extra; if (in >> extra) throw std::runtime_error("Unexpected trailing data in save file.");
    if (s.cells.size()!=static_cast<std::size_t>(s.width*s.height) || s.robots.empty() || s.player_index>=s.robots.size())
        throw std::runtime_error("Inconsistent save file.");
    return s;
}
