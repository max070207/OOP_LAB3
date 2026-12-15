#include "keyboard_input.h"

#include <string>
#include <sstream>
#include <stdexcept>

KeyboardInput::KeyboardInput(std::istream& input, const ControlConfig& config) : input_(input), config_(config) {}

Action KeyboardInput::ReadAction() {
    std::string line;
    while (std::getline(input_, line)) {
        if (line.empty()) {
            return Action(ActionType::kEndTurn);
        }
        if (line.size() == 1 && line[0] == 'p') {
            return Action(ActionType::kSave);
        }
        ControlCommand command = ControlCommand::kQuit;
        if (!config_.FindCommand(line[0], command)) {
            continue;
        }
        if (command == ControlCommand::kUseAbility) {
            int index = 0;
            int row = 0;
            int column = 0;
            bool has_target = false;
            if (!ReadAbilityCommand(line, index, has_target, row, column)) {
                continue;
            }
            if (has_target) {
                return Action(ActionType::kUseAbility, index - 1, Position{row, column});
            }
            return Action(ActionType::kUseAbility, index - 1);
        }
        if (line.size() == 1) {
            return ToAction(command);
        }
    }
    return Action(ActionType::kQuit);
}

int KeyboardInput::ReadChoice(int option_count) {
    std::string line;
    while (std::getline(input_, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream stream(line);
        int choice = 0;
        if (!(stream >> choice) || choice < 0 || choice >= option_count) {
            continue;
        }
        std::string extra;
        if (stream >> extra) {
            continue;
        }
        return choice;
    }
    return 0;
}

std::string KeyboardInput::GetHelp() const {
    return config_.GetHelp() + ", p - save";
}

Action KeyboardInput::ToAction(ControlCommand command) const {
    switch (command) {
        case ControlCommand::kMoveUp:
            return Action(Direction::kUp);
        case ControlCommand::kMoveDown:
            return Action(Direction::kDown);
        case ControlCommand::kMoveLeft:
            return Action(Direction::kLeft);
        case ControlCommand::kMoveRight:
            return Action(Direction::kRight);
        case ControlCommand::kEndTurn:
            return Action(ActionType::kEndTurn);
        case ControlCommand::kQuit:
            return Action(ActionType::kQuit);
        case ControlCommand::kSwitchView:
            return Action(ActionType::kSwitchView);
        case ControlCommand::kUseAbility:
            break;
        default:
            break;
    }
    throw std::logic_error("This command needs more data.");
}

bool KeyboardInput::ReadAbilityCommand(const std::string& line, int& index, bool& has_target, int& row, int& column) const {
	std::istringstream stream(line);
	char command = ' ';
	stream >> command;
    if (!(stream >> index) || index < 1) {
        return false;
    }
	has_target = false;
	if (stream >> row) {
        if (!(stream >> column)) { return false; }
		has_target = true;
    } else if (!stream.eof()) {
		return false;
	}
	std::string extra;
	return !(stream >> extra);
}
std::string KeyboardInput::ReadLine(const std::string& prompt) {
    (void)prompt;
    std::string line;
    if (!std::getline(input_, line)) return "";
    return line;
}
