#ifndef __COMMANDS_H
#define __COMMANDS_H

// Forward declaration
class Game;

class cmd {
public:
    struct command { virtual ~command() = default; };
    using queue = std::queue<command*>;

    /// <summary>
    /// Parses and generates a command object from a string.
    /// </summary>
    /// <param name="st">The string to parse.</param>
    /// <returns>A pointer to the generated command, or nullptr
    /// if the string does not represent a valid command.</returns>
    static command* parse(const std::string& st);

    /// <summary>
    /// Executes a command. The command object will be destroyed
    /// once the command has been executed.
    /// </summary>
    /// <param name="cmd">A pointer to the command object.</param>
    static void execute(Game& game, command* cmd);

    /// <summary>
    /// cmd::set_dpi holds data necessary to change the DPI scaling
    /// factor of the rendering and GUI.
    /// </summary>
    struct set_dpi: public command {
        set_dpi(float dpi): command(), dpi(dpi) { }
        float dpi = 1.0;
    };

};

#endif
