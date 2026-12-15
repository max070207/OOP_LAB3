#pragma once

#include "position.h"
#include "robot.h"
#include "bounded_value.h"

#include <vector>

class RobotFactory {
public:
    RobotFactory(Position top_left, const Robot& robot_template, int interval, int robot_limit);
    RobotFactory(Position top_left, const Robot& robot_template, int interval, int remaining_turns, int robots_left);
    Position GetTopLeft() const;
    const Robot& GetRobotTemplate() const;
    int GetInterval() const;
    int GetRemainingTurns() const;
    int GetRobotsLeft() const;

    std::vector<Position> GetOccupiedPositions() const;
    std::vector<Position> GetAdjacentPositions() const;
    bool IsActive() const;
    bool IsReady() const;
    void AdvanceTurn();
    Robot Produce();

private:
    Position top_left_;
    Robot robot_template_;
    BoundedValue turns_until_production_;
    int robots_left_;
};