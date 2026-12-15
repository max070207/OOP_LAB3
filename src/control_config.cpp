#include "control_config.h"

const int kCommandCount = 8;

ControlConfig::ControlConfig() : keys_{{ControlCommand::kMoveUp, 'w'}, {ControlCommand::kMoveDown, 's'}, {ControlCommand::kMoveLeft, 'a'}, {ControlCommand::kMoveRight, 'd'}, {ControlCommand::kUseAbility, 'f'}, {ControlCommand::kEndTurn, 'e'}, {ControlCommand::kSwitchView, 'v'}, {ControlCommand::kQuit, 'q'}} {};

ControlConfig::ControlConfig(const std::map<ControlCommand, char>& keys) : keys_(keys) {
    if (keys.size() != kCommandCount) {
        throw std::invalid_argument("Every command must have a key.");
    }
    std::set<char> used;
    for (const auto& entry : keys) {
        if (!used.insert(entry.second).second) {
            throw std::invalid_argument("A key cannot be used for two commands.");
        }
    }
}

bool ControlConfig::FindCommand(char key, ControlCommand& command) const {
    for (const auto& entry : keys_) {
        if (entry.second == key) {
            command = entry.first;
            return true;
        }
    }
    return false;
}

char ControlConfig::GetKey(ControlCommand command) const {
    return keys_.at(command);
}

std::string ControlConfig::GetHelp() const {
    std::string help;
    help += "w / a / s / d - move, ";
    help += "f N [row col] - ability, ";
    help += "e - end turn, ";
    help += "v - view mode, ";
    help += "q - quit";
    return help;
}