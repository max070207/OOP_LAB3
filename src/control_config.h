#pragma once

#include <map>
#include <set>
#include <stdexcept>
#include <string>

#include "control_command.h"

class ControlConfig {
public:
    ControlConfig();
    ControlConfig(const std::map<ControlCommand, char>& keys);

    bool FindCommand(char key, ControlCommand& command) const;
    char GetKey(ControlCommand command) const;
    std::string GetHelp() const;

private:
    std::map<ControlCommand, char> keys_;
};