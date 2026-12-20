#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>

class Context;

class ShellError : public std::runtime_error {
public:
    explicit ShellError(const std::string& message)
        : std::runtime_error(message) {}
};

class Command {
public:
    virtual ~Command() = default;

    virtual void execute(
        Context& context,
        const std::vector<std::string>& args,
        std::istream& in,
        std::ostream& out
    ) = 0;
};

#endif