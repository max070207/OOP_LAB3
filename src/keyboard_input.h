#pragma once

#include "command_source.h"
#include "control_config.h"

#include <istream>

class KeyboardInput : public CommandSource {
public:
    KeyboardInput(std::istream& input, const ControlConfig& config);
    
    Action ReadAction() override;
    int ReadChoice(int option_count) override;
    std::string GetHelp() const override;
    std::string ReadLine(const std::string& prompt) override;

private:
    std::istream& input_;
    ControlConfig config_;

    Action ToAction(ControlCommand command) const;
    bool ReadAbilityCommand(const std::string& line, int& index, bool& has_target, int& row, int& column) const;
};