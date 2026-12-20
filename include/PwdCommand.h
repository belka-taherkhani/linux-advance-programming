#ifndef PWDCOMMAND_H
#define PWDCOMMAND_H

#include <string>
#include <vector>
#include "Command.h"
#include "CommandUtils.h"
#include "Context.h"

class PwdCommand : public Command {
public:
    void execute(Context& context,
                 const std::vector<std::string>& args,
                 std::istream&,
                 std::ostream& out) override {
        checkOptions(args, "");

        if (!args.empty()) {
            throw ShellError("too many arguments");
        }

        out << context.getCurrentPath() << "\n";
    }
};

#endif