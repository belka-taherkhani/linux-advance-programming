#include "NanoCommand.h"
#include "Context.h"
#include "FileSystem.h"
#include "Directory.h"
#include "File.h"

#include <string>

void NanoCommand::execute(
    Context& context,
    const std::vector<std::string>& args,
    std::istream& in,
    std::ostream& out
) {
    if (args.empty()) {
        throw ShellError("nano: missing file operand");
    }

    if (args.size() > 1) {
        throw ShellError("nano: too many arguments");
    }

    const std::string path = args[0];

    FileSystem& fs = context.getFileSystem();
    PathError error;

    Node* node = fs.resolve(path, error);

    File* file = nullptr;
    Directory* parent = nullptr;
    std::string fileName;

    if (error == PATH_OK && node != nullptr) {
        if (node->isDirectory()) {
            throw ShellError("nano: " + path + ": Is a directory");
        }

        file = static_cast<File*>(node);
    }
    else {
        std::size_t pos = path.find_last_of('/');

        std::string parentPath;
        
        if (pos == std::string::npos) {
            parentPath = ".";
            fileName = path;
        }
        else {
            parentPath = (pos == 0) ? "/" : path.substr(0, pos);
            fileName = path.substr(pos + 1);
        }

        if (fileName.empty() || fileName == "." || fileName == "..") {
            throw ShellError("nano: " + path + ": Is a directory");
        }

        Node* parentNode = fs.resolve(parentPath, error);

        if (error == PATH_NOT_A_DIRECTORY) {
            throw ShellError("nano: " + path + ": Not a directory");
        }

        if (error != PATH_OK || parentNode == nullptr) {
            throw ShellError("nano: " + path + ": No such file or directory");
        }

        if (!parentNode->isDirectory()) {
            throw ShellError("nano: " + path + ": Not a directory");
        }

        parent = static_cast<Directory*>(parentNode);

        if (parent->getChild(fileName) != nullptr) {
            throw ShellError("nano: " + path + ": cannot open file");
        }
    }

    std::string content;
    std::string line;
    bool save = false;

    if (file != nullptr) {
    out << file->getContent();
}
    while (std::getline(in, line)) {
        if (line == ":wq") {
            save = true;
            break;
        }

        if (line == ":q") {
            return;
        }

        content += line + "\n";
    }

    if (!save) {
        return;
    }

    if (file != nullptr) {
    file->setContent(content);
}
    else {
        file = new File();
        file->append(content);
        parent->addChild(fileName, file);
    }

    out << "[nano] saved '" << path
        << "' (" << file->size() << " bytes)\n";
}