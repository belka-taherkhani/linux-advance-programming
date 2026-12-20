#ifndef CDCOMMAND_H
#define CDCOMMAND_H

#include <string>
#include <vector>
#include "Command.h"
#include "CommandUtils.h"
#include "Context.h"

class CdCommand : public Command {
public:
    void execute(Context& context,
                 const std::vector<std::string>& args,
                 std::istream&,
                 std::ostream&) override {
        checkOptions(args, "");

        if (args.size() > 1) {
            throw ShellError("too many arguments");
        }

        if (args.empty()) {
            context.setCurrent(context.getHome());
            return;
        }

        const std::string& path = args[0];
        PathError error;
        Node* node = context.getFileSystem().resolve(path, error);

        if (error == PATH_NOT_FOUND) {
            throw ShellError(path + ": No such file or directory");
        }
        if (error == PATH_NOT_A_DIRECTORY || !node->isDirectory()) {
            throw ShellError(path + ": Not a directory");
        }

        context.setCurrent(static_cast<Directory*>(node));
    }
};

#endif