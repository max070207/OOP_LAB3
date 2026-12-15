#include "robot_registry.h"

#include <stdexcept>

RobotRegistry::RobotRegistry() {}

Robot* RobotRegistry::AddRobot(const Robot& robot, Position position) {
    if (IsOccupied(position)) {
        throw std::invalid_argument("Cell is not free.");
    }
    robots_.push_back(std::make_unique<Robot>(robot));
    positions_.push_back(position);
    return robots_.back().get();
}

bool RobotRegistry::IsOccupied(Position position) const {
    return FindIndexAt(position) != robots_.size();
}

Robot* RobotRegistry::FindRobotAt(Position position) {
    std::size_t index = FindIndexAt(position);
    if (index == robots_.size()) {
        return nullptr;
    }
    return robots_[index].get();
}

const Robot* RobotRegistry::FindRobotAt(Position position) const {
    std::size_t index = FindIndexAt(position);
    if (index == robots_.size()) {
        return nullptr;
    }
    return robots_[index].get();
}

Position RobotRegistry::GetPosition(const Robot& robot) const {
    std::size_t index = GetIndexOf(robot);
    return positions_[index];
}

void RobotRegistry::MoveRobot(const Robot& robot, Position new_position) {
    std::size_t index = GetIndexOf(robot);
    if (IsOccupied(new_position)) {
        throw std::invalid_argument("Cell is not free.");
    }
    positions_[index] = new_position;
}

int RobotRegistry::CountAliveRobots(Team team) const {
    int alive_count = 0;
    for (std::size_t i = 0; i < robots_.size(); ++i) {
        if (robots_[i]->IsAlive() && robots_[i]->GetTeam() == team) {
            alive_count++;
        }
    }
    return alive_count;
}

std::vector<Robot*> RobotRegistry::GetAliveRobots() {
    std::vector<Robot*> alive_robots;
    for (std::size_t i = 0; i < robots_.size(); ++i) {
        if (robots_[i]->IsAlive()) {
            alive_robots.push_back(robots_[i].get());
        }
    }
    return alive_robots;
}

void RobotRegistry::RemoveDeadRobots() {
    for (std::size_t count = robots_.size(); count > 0; --count) {
        std::size_t index = count - 1;
        if (!robots_[index]->IsAlive()) {
            robots_.erase(robots_.begin() + index);
            positions_.erase(positions_.begin() + index);
        }
    }
}

std::size_t RobotRegistry::FindIndexAt(Position position) const {
    for (std::size_t i = 0; i < robots_.size(); ++i) {
        if (robots_[i]->IsAlive() && positions_[i].IsEqualTo(position)) {
            return i;
        }
    }
    return robots_.size();
}

std::size_t RobotRegistry::GetIndexOf(const Robot& robot) const {
    for (std::size_t i = 0; i < robots_.size(); ++i) {
        if (robots_[i].get() == &robot) {
            return i;
        }
    }
    throw std::invalid_argument("Robot is not registered.");
}
std::size_t RobotRegistry::GetRobotCount() const {
    return robots_.size();
}

const Robot& RobotRegistry::GetRobotAt(std::size_t index) const {
    if (index >= robots_.size()) {
        throw std::out_of_range("Robot index is out of range.");
    }
    return *robots_[index];
}

Position RobotRegistry::GetPositionAt(std::size_t index) const {
    if (index >= positions_.size()) {
        throw std::out_of_range("Robot index is out of range.");
    }
    return positions_[index];
}
