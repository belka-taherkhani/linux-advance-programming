#ifndef FILECOMMAND_H
#define FILECOMMAND_H

#include <string>
#include <vector>
#include "Command.h"
#include "CommandUtils.h"
#include "Context.h"

class FileCommand : public Command {
public:
    void execute(Context& context,
                 const std::vector<std::string>& args,
                 std::istream&,
                 std::ostream& out) override {
        checkOptions(args, "");

        if (args.empty()) {
            throw ShellError("missing operand");
        }

        std::vector<std::string> lines;
        int n = args.size();
        for (int i = 0; i < n; i++) {
            const std::string& path = args[i];
            PathError error;
            Node* node = context.getFileSystem().resolve(path, error);

            if (error == PATH_NOT_FOUND) {
                throw ShellError("cannot open '" + path + "' (No such file or directory)");
            }
            if (error == PATH_NOT_A_DIRECTORY) {
                throw ShellError("cannot open '" + path + "' (Not a directory)");
            }

            lines.push_back(path + ": " + typeOf(node));
        }

        for (int i = 0; i < n; i++) {
            out << lines[i] << "\n";
        }
    }

private:
    std::string typeOf(const Node* node) const {
        if (node->isDirectory()) {
            return "directory";
        }
        if (node->size() == 0) {
            return "empty";
        }
        std::string name = node->getParent()->nameOf(node);
        if (endsWith(name, ".cpp") || endsWith(name, ".h")) {
            return "C++ source, ASCII text";
        }
        return "ASCII text";
    }

    bool endsWith(const std::string& text, const std::string& suffix) const {
        if (text.size() < suffix.size()) {
            return false;
        }
        return text.substr(text.size() - suffix.size()) == suffix;
    }
};

#endif