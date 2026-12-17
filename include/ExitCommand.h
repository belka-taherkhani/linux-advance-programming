#ifndef EXITCOMMAND_H
#define EXITCOMMAND_H

#include "Command.h"
#include <functional>

class ExitCommand : public Command {
public:
    explicit ExitCommand(std::function<void()> exitCallback);

    void execute(
        Context& context,
        const std::vector<std::string>& args,
        std::istream& in,
        std::ostream& out
    ) override;

private:
    std::function<void()> exitCallback_;
};

#endif