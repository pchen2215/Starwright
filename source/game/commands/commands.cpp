#include "commands.h"
#include "game/game.h"
#include <sstream>
#include <string_view>

const std::unordered_set<std::string> VALID_COMMANDS = {
    "set_dpi",
};

cmd::command* cmd::parse(const std::string& st) {
    std::stringstream sstr(st);

    // Read all tokens
    std::vector<std::string> tokens;
    std::string token;
    while (sstr >> token) { tokens.push_back(token); }

    // Read command
    if (!VALID_COMMANDS.contains(tokens[0])) { return nullptr; }

    // set_dpi commands
    if (tokens[0] == "set_dpi") {
        float dpi = std::stof(tokens[1]);
        return new set_dpi(dpi);
    }
    return nullptr;
}

void cmd::execute(Game& game, command* cmd) {
    // Execute set_dpi command
    if (set_dpi* set_dpi_cmd = dynamic_cast<set_dpi*>(cmd)) {
        game.set_dpi(set_dpi_cmd->dpi);
    }
    delete cmd;
}
