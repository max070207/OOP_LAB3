#pragma once

#include <string>

#include "action.h"

class CommandSource {
public:
    virtual Action ReadAction() = 0;
    virtual ~CommandSource() = default;
    virtual int ReadChoice(int option_count) = 0;
    virtual std::string GetHelp() const = 0;
    virtual std::string ReadLine(const std::string& prompt) = 0;
};