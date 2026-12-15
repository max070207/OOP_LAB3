#pragma once

#include <fstream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "control_config.h"

class ControlConfigLoader {
public:
    ControlConfigLoader();

    ControlConfig Load(const std::string& path);
    std::string GetMessage() const;

private:
    std::string message_;

    ControlConfig ReadFile(const std::string& path) const;
    std::string Trim(const std::string& text) const;
    bool FindCommandByName(const std::string& name, ControlCommand& command) const;
    std::string GetCommandName(ControlCommand command) const;
};