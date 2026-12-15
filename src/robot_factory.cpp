#include "robot_factory.h"
#include <stdexcept>
#include <vector>

RobotFactory::RobotFactory(Position top_left, const Robot& robot_template, int interval, int robot_limit) : top_left_(top_left), robot_template_(robot_template), turns_until_production_(interval, interval), robots_left_(robot_limit) {
	if (robot_limit <= 0) {
		throw std::invalid_argument("Robot limit should be positive.");
	}
	if (robot_template.GetTeam() != Team::kEnemies) {
		throw std::invalid_argument("Robot team should be enemies.");
	}
}

std::vector<Position> RobotFactory::GetOccupiedPositions() const {
	const int row = top_left_.GetRow();
	const int column = top_left_.GetColumn();
	return {Position{row, column}, Position{row, column + 1},
			Position{row + 1, column}, Position{row + 1, column + 1}};
}

std::vector<Position> RobotFactory::GetAdjacentPositions() const {
	const int row = top_left_.GetRow();
	const int column = top_left_.GetColumn();
	return {Position{row - 1, column}, Position{row - 1, column + 1},
			Position{row + 2, column}, Position{row + 2, column + 1},
			Position{row, column - 1}, Position{row + 1, column - 1},
			Position{row, column + 2}, Position{row + 1, column + 2}};
}

bool RobotFactory::IsActive() const {
	return robots_left_ > 0;
}

bool RobotFactory::IsReady() const {
	return IsActive() && turns_until_production_.IsEmpty();
}

void RobotFactory::AdvanceTurn() {
	if (IsActive() && !turns_until_production_.IsEmpty()) {
		turns_until_production_.Decrease(1);
	}
}

Robot RobotFactory::Produce() {
	if (!IsReady()) {
		throw std::logic_error("Robot factory is not ready");
	}
	--robots_left_;
	turns_until_production_.Fill();
	return robot_template_;
}
RobotFactory::RobotFactory(Position top_left, const Robot& robot_template, int interval, int remaining_turns, int robots_left)
    : top_left_(top_left), robot_template_(robot_template), turns_until_production_(interval, remaining_turns), robots_left_(robots_left) {
    if (interval <= 0 || remaining_turns < 0 || remaining_turns > interval || robots_left < 0) {
        throw std::invalid_argument("Invalid restored factory state.");
    }
    if (robot_template.GetTeam() != Team::kEnemies) {
        throw std::invalid_argument("Robot team should be enemies.");
    }
}

Position RobotFactory::GetTopLeft() const { return top_left_; }
const Robot& RobotFactory::GetRobotTemplate() const { return robot_template_; }
int RobotFactory::GetInterval() const { return turns_until_production_.GetMaximum(); }
int RobotFactory::GetRemainingTurns() const { return turns_until_production_.GetCurrent(); }
int RobotFactory::GetRobotsLeft() const { return robots_left_; }
