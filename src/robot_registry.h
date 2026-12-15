#pragma once

#include <vector>
#include <cstddef>
#include <memory>

#include "robot.h"
#include "position.h"
#include "team.h"

class RobotRegistry {
public:
    RobotRegistry();

    Robot* AddRobot(const Robot& robot, Position position);
    bool IsOccupied(Position position) const;
    Robot* FindRobotAt(Position position);
    const Robot* FindRobotAt(Position position) const;
    Position GetPosition(const Robot& robot) const;
    void MoveRobot(const Robot& robot, Position new_position);
    int CountAliveRobots(Team team) const;
    std::vector<Robot*> GetAliveRobots();
    std::size_t GetRobotCount() const;
    const Robot& GetRobotAt(std::size_t index) const;
    Position GetPositionAt(std::size_t index) const;
    void RemoveDeadRobots();

private:
    std::vector<std::unique_ptr<Robot>> robots_;
    std::vector<Position> positions_;

    std::size_t FindIndexAt(Position position) const;
    std::size_t GetIndexOf(const Robot& robot) const;
};