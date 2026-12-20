#include "Shell.h"
#include "ExitCommand.h"
#include "NanoCommand.h"
#include "Wildcard.h"
#include "MvCommand.h"
#include "CdCommand.h"
#include "LsCommand.h"
#include "PwdCommand.h"
#include "FileCommand.h"

#include <sstream>
#include <iostream>
#include <utility>

Shell::Shell(Context& context)
    : context_(context) {

    registerCommand(
        "exit",
        std::make_unique<ExitCommand>(
            [this]() {
                running_ = false;
            }
        )
    );

    registerCommand(
        "nano",
        std::make_unique<NanoCommand>()
    );

    registerCommand(
        "mv",
        std::make_unique<MvCommand>()
    );
  registerCommand(
    "cd",
    std::make_unique<CdCommand>()
);

registerCommand(
    "ls",
    std::make_unique<LsCommand>()
);

registerCommand(
    "pwd",
    std::make_unique<PwdCommand>()
);

registerCommand(
    "file",
    std::make_unique<FileCommand>()
);
}
void Shell::registerCommand(
    const std::string& name,
    std::unique_ptr<Command> command
) {
    commands_[name] = std::move(command);
}

std::vector<std::string> Shell::parseLine(
    const std::string& line
) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string word;

    while (stream >> word) {
        tokens.push_back(word);
    }

    return tokens;
}

std::string Shell::makePrompt() const {
    std::string path = context_.getCurrentPath();

    if (path == "/home/ali") {
        path = "~";
    }
    else if (path.find("/home/ali/") == 0) {
        path = "~/" + path.substr(10);
    }

    return "ali@linux-sim:" + path + "$ ";
}

void Shell::run(std::istream& in, std::ostream& out) {
    running_ = true;

    std::string line;

    while (running_) {
        out << makePrompt();

        if (!std::getline(in, line)) {
            break;
        }

        executeLine(line, in, out);
    }
}

void Shell::executeLine(
    const std::string& line,
    std::istream& in,
    std::ostream& out
) {
    std::vector<std::string> tokens = parseLine(line);

    if (tokens.empty()) {
        return;
    }

    std::string commandName = tokens[0];

    std::vector<std::string> args(
        tokens.begin() + 1,
        tokens.end()
    );

    for (std::string& arg : args) {
        if (arg == "~") {
            arg = "/home/ali";
        }
        else if (arg.size() >= 2 &&
                 arg[0] == '~' &&
                 arg[1] == '/') {
            arg = "/home/ali" + arg.substr(1);
        }
    }

    std::vector<std::string> expandedArgs;

for (const std::string& arg : args) {
    
    std::vector<std::string> matches =
        expandWildcard(arg, context_.getFileSystem());

    expandedArgs.insert(
        expandedArgs.end(),
        matches.begin(),
        matches.end()
    );
}

args.swap(expandedArgs);
    if (commandName == "help") {
        out << "Available commands:\n";
        out << "  help  - Show available commands\n";
        out << "  clear - Clear the terminal screen\n";
        out << "  exit  - Exit the shell\n";
        out << "  nano  - Edit a file\n";
        out << "  mv    - Move or rename a file\n";
        out << "  cd    - Change directory\n";
        out << "  ls    - List directory contents\n";
        out << "  pwd   - Print working directory\n";
        out << "  file  - Show file information\n";
        return;
    }

    if (commandName == "clear") {
        out << "\033[2J\033[H";
        return;
    }
    
    auto it = commands_.find(commandName);

    if (it == commands_.end()) {
        out << "bash: " << commandName
            << ": command not found\n";
        return;
    }

    try {
        it->second->execute(context_, args, in, out);
    }
    catch (const std::exception& e) {
        out << e.what() << '\n';
    }
}