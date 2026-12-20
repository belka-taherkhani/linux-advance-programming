#ifndef SHELL_H
#define SHELL_H

#include "Command.h"
#include "Context.h"

#include <map>
#include <memory>
#include <string>
#include <vector>
#include <istream>
#include <ostream>

class Shell {
public:
    explicit Shell(Context& context);

    void run(std::istream& in, std::ostream& out);

    void executeLine(
        const std::string& line,
        std::istream& in,
        std::ostream& out
    );

    void registerCommand(
        const std::string& name,
        std::unique_ptr<Command> command
    );

private:
    Context& context_;

    std::map<std::string, std::unique_ptr<Command>> commands_;

    bool running_ = true;

    std::vector<std::string> parseLine(
        const std::string& line
    );

    std::string makePrompt() const;
};

#endif