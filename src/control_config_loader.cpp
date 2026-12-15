#include "control_config_loader.h"

const std::vector<std::pair<std::string, ControlCommand>> kCommandNames = {{"move_up", ControlCommand::kMoveUp}, {"move_down", ControlCommand::kMoveDown}, {"move_left", ControlCommand::kMoveLeft}, {"move_right", ControlCommand::kMoveRight}, {"use_ability", ControlCommand::kUseAbility}, {"end_turn", ControlCommand::kEndTurn}, {"switch_view", ControlCommand::kSwitchView}, {"quit", ControlCommand::kQuit}};

ControlConfigLoader::ControlConfigLoader() : message_() {}

ControlConfig ControlConfigLoader::Load(const std::string& path) {
    message_ = "";
    try {
        return ReadFile(path);
    } catch (const std::exception& error) {
        message_ = "Controls file \"" + path + "\" is not used: " + error.what() + " Default controls are set.";
        return ControlConfig();
    }
}

std::string ControlConfigLoader::GetMessage() const {
    return message_;
}

ControlConfig ControlConfigLoader::ReadFile(const std::string& path) const {
    std::ifstream file(path);
    if (!file) {
        throw std::invalid_argument("the file cannot be opened.");
    }
    std::map<ControlCommand, char> keys;
    std::map<char, ControlCommand> owners;
    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        ++line_number;
        line = Trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::string where = "line " + std::to_string(line_number) + ": ";
        std::size_t equals = line.find('=');
        if (equals == std::string::npos) {
            throw std::invalid_argument(where + "there is no '='.");
        }
        std::string name = Trim(line.substr(0, equals));
        std::string key_text = Trim(line.substr(equals + 1));
        ControlCommand command = ControlCommand::kQuit;
        if (!FindCommandByName(name, command)) {
            throw std::invalid_argument(where + "unknown command '" + name + "'.");
        }
        if (key_text.size() != 1) {
            throw std::invalid_argument(where + "a key must be exactly one character.");
        }
        char key = key_text[0];
        if (keys.count(command) > 0 && keys[command] != key) {
            throw std::invalid_argument(where + "command '" + name + "' has different keys.");
        }
        if (owners.count(key) > 0 && owners[key] != command) {
            throw std::invalid_argument(where + "key '" + std::string(1, key) + "' is used for '" + GetCommandName(owners[key]) + "' and '" + name + "'.");
        }
        keys[command] = key;
        owners[key] = command;
    }
    for (const auto& entry : kCommandNames) {
        if (keys.count(entry.second) == 0) {
            throw std::invalid_argument("command '" + entry.first + "' has no key.");
        }
    }
    return ControlConfig(keys);
}

std::string ControlConfigLoader::Trim(const std::string& text) const {
    auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

bool ControlConfigLoader::FindCommandByName(const std::string& name, ControlCommand& command) const {
    for (const auto& entry : kCommandNames) {
        if (entry.first == name) {
            command = entry.second;
            return true;
        }
    }
    return false;
}

std::string ControlConfigLoader::GetCommandName(ControlCommand command) const {
    for (const auto& entry : kCommandNames) {
        if (entry.second == command) {
            return entry.first;
        }
    }
    return "?";
}