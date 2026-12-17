#include "ExitCommand.h"

ExitCommand::ExitCommand(std::function<void()> exitCallback)
    : exitCallback_(exitCallback) {
}

void ExitCommand::execute(
    Context& context,
    const std::vector<std::string>& args,
    std::istream& in,
    std::ostream& out
) {
    if (!args.empty()) {
        throw ShellError("exit: too many arguments");
    }

    exitCallback_();
}