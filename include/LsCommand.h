#ifndef LSCOMMAND_H
#define LSCOMMAND_H

#include <iomanip>
#include <map>
#include <string>
#include <vector>
#include "Command.h"
#include "CommandUtils.h"
#include "Context.h"

class LsCommand : public Command {
public:
    void execute(Context& context,
                 const std::vector<std::string>& args,
                 std::istream&,
                 std::ostream& out) override {
        checkOptions(args, "la");

        bool showAll = false;
        bool longFormat = false;
        std::vector<std::string> paths;
        splitArgs(args, showAll, longFormat, paths);

        if (paths.empty()) {
            paths.push_back(".");
        }

        // مرحله ۱: همه‌ی آدرس‌ها را بررسی کن (هنوز چیزی چاپ نمی‌شود)
        std::vector<std::string> filePaths;
        std::vector<Node*> fileNodes;
        std::vector<std::string> dirPaths;
        std::vector<Directory*> dirNodes;

        int n = paths.size();
        for (int i = 0; i < n; i++) {
            const std::string& path = paths[i];
            PathError error;
            Node* node = context.getFileSystem().resolve(path, error);

            if (error == PATH_NOT_FOUND) {
                throw ShellError("cannot access '" + path + "': No such file or directory");
            }
            if (error == PATH_NOT_A_DIRECTORY) {
                throw ShellError("cannot access '" + path + "': Not a directory");
            }

            if (node->isDirectory()) {
                dirPaths.push_back(path);
                dirNodes.push_back(static_cast<Directory*>(node));
            } else {
                filePaths.push_back(path);
                fileNodes.push_back(node);
            }
        }

        // مرحله ۲: چاپ (اول فایل‌ها، بعد پوشه‌ها)
        bool printedSomething = false;

        int fileCount = filePaths.size();
        for (int i = 0; i < fileCount; i++) {
            printEntry(out, filePaths[i], fileNodes[i], longFormat);
            printedSomething = true;
        }

        bool withHeading = paths.size() > 1;
        int dirCount = dirPaths.size();
        for (int i = 0; i < dirCount; i++) {
            if (withHeading) {
                if (printedSomething) {
                    out << "\n";
                }
                out << dirPaths[i] << ":\n";
                printedSomething = true;
            }
            listDirectory(out, dirNodes[i], showAll, longFormat);
        }
    }

private:
    void splitArgs(const std::vector<std::string>& args,
                   bool& showAll,
                   bool& longFormat,
                   std::vector<std::string>& paths) const {
        int n = args.size();
        for (int i = 0; i < n; i++) {
            const std::string& word = args[i];
            int len = word.size();
            if (len > 1 && word[0] == '-') {
                for (int k = 1; k < len; k++) {
                    if (word[k] == 'a') showAll = true;
                    if (word[k] == 'l') longFormat = true;
                }
            } else {
                paths.push_back(word);
            }
        }
    }

    void listDirectory(std::ostream& out, const Directory* dir,
                       bool showAll, bool longFormat) const {
        if (showAll) {
            const Node* parent = dir;
            if (dir->getParent() != NULL) {
                parent = dir->getParent();
            }
            printEntry(out, ".", dir, longFormat);
            printEntry(out, "..", parent, longFormat);
        }

        const std::map<std::string, Node*>& children = dir->getChildren();
        for (const auto& entry : children) {
            const std::string& name = entry.first;
            if (!showAll && name[0] == '.') {
                continue;
            }
            printEntry(out, name, entry.second, longFormat);
        }
    }

    void printEntry(std::ostream& out, const std::string& name,
                    const Node* node, bool longFormat) const {
        if (longFormat) {
            char type = '-';
            if (node->isDirectory()) {
                type = 'd';
            }
            out << type << " " << std::setw(6) << node->size() << " ";
        }
        out << name << "\n";
    }
};

#endif