#include "game_saver.h"
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <cstdio>
#include <stdexcept>

namespace {
void WriteRobot(std::ostream& out, const RobotState& r) {
    out << static_cast<int>(r.team) << ' '
        << r.health.maximum << ' ' << r.health.current << ' '
        << r.energy.maximum << ' ' << r.energy.current << ' '
        << r.experience.maximum << ' ' << r.experience.current << ' '
        << r.movement_points.maximum << ' ' << r.movement_points.current << ' '
        << r.attack << ' ' << r.vision_radius << ' ' << r.rank << ' ' << r.pending_rank_ups << '\n';
    out << r.abilities.size() << '\n';
    for (const auto& a : r.abilities) {
        out << static_cast<int>(a.type) << ' ' << a.parameters.size();
        for (int p : a.parameters) out << ' ' << p;
        out << '\n';
    }
    out << r.statuses.size() << '\n';
    for (const auto& s : r.statuses) {
        out << static_cast<int>(s.type) << ' ' << s.parameters.size();
        for (int p : s.parameters) out << ' ' << p;
        out << '\n';
    }
}
}

void GameSaver::Save(const GameSnapshot& s, const std::string& path) {
    if (path.empty()) throw std::invalid_argument("Save path is empty.");
    const std::filesystem::path destination(path);
    const std::filesystem::path temporary = destination.string() + ".tmp";
    std::ofstream out(temporary, std::ios::trunc);
    if (!out) throw std::runtime_error("Cannot open temporary save file for writing.");
    out << "ROBOT_GAME_SAVE " << s.version << '\n';
    out << std::quoted(s.mode) << '\n' << std::quoted(s.random_state) << '\n' << s.level_number << ' ' << s.width << ' ' << s.height << '\n';
    out << s.player_index << '\n' << s.cells.size() << '\n';
    for (const auto& c : s.cells) {
        out << static_cast<int>(c.terrain) << ' ' << c.statuses.size();
        for (auto st : c.statuses) out << ' ' << static_cast<int>(st);
        out << '\n';
    }
    out << s.robots.size() << '\n';
    for (const auto& r : s.robots) {
        out << r.position.GetRow() << ' ' << r.position.GetColumn() << '\n';
        WriteRobot(out, r.state);
    }
    out << s.factories.size() << '\n';
    for (const auto& f : s.factories) {
        out << f.top_left.GetRow() << ' ' << f.top_left.GetColumn() << ' '
            << f.interval << ' ' << f.remaining_turns << ' ' << f.robots_left << '\n';
        WriteRobot(out, f.robot_template);
    }
    out.flush();
    if (!out) {
        out.close();
        std::filesystem::remove(temporary);
        throw std::runtime_error("Failed while writing save file.");
    }
    out.close();
    std::error_code error;
    if (std::filesystem::exists(destination)) {
        std::filesystem::remove(destination, error);
        if (error) {
            std::filesystem::remove(temporary);
            throw std::runtime_error("Cannot replace existing save file: " + error.message());
        }
    }
    std::filesystem::rename(temporary, destination, error);
    if (error) {
        std::filesystem::remove(temporary);
        throw std::runtime_error("Cannot replace save file: " + error.message());
    }
}
