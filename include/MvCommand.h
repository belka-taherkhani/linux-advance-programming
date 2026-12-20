#ifndef MVCOMMAND_H
#define MVCOMMAND_H

#include "Command.h"

class MvCommand : public Command {
public:
    void execute(
        Context& context,
        const std::vector<std::string>& args,
        std::istream& in,
        std::ostream& out
    ) override;
};

#endif