.
#ifndef SHELL_ERROR_H
#define SHELL_ERROR_H

#include <stdexcept>
#include <string>

class ShellError : public std::runtime_error {
public:
    ShellError(
        const std::string& command,
        const std::string& message
    )
        : std::runtime_error(message),
          command_(command) {}

    const std::string& getCommand() const {
        return command_;
    }

private:
    std::string command_;
};

#endif