#include "MvCommand.h"
#include "Context.h"
#include "FileSystem.h"
#include "Directory.h"
#include "Node.h"

#include <string>
#include <vector>

namespace {

std::string trimTrailingSlashes(const std::string& path) {
    std::string result = path;

    while (result.size() > 1 && result.back() == '/') {
        result.pop_back();
    }

    return result;
}

std::string getBaseName(const std::string& path) {
    std::string clean = trimTrailingSlashes(path);

    std::size_t pos = clean.find_last_of('/');

    if (pos == std::string::npos) {
        return clean;
    }

    return clean.substr(pos + 1);
}

std::string getParentPath(const std::string& path) {
    std::string clean = trimTrailingSlashes(path);

    std::size_t pos = clean.find_last_of('/');

    if (pos == std::string::npos) {
        return ".";
    }

    if (pos == 0) {
        return "/";
    }

    return clean.substr(0, pos);
}

std::string joinPath(
    const std::string& directory,
    const std::string& name
) {
    if (directory.empty() || directory == ".") {
        return directory.empty() ? name : "./" + name;
    }

    if (directory == "/") {
        return "/" + name;
    }

    return trimTrailingSlashes(directory) + "/" + name;
}

std::string pathErrorText(PathError error) {
    if (error == PATH_NOT_A_DIRECTORY) {
        return "Not a directory";
    }

    return "No such file or directory";
}

bool isInsideDirectory(
    Directory* directory,
    Node* possibleParent
) {
    Node* current = possibleParent;

    while (current != nullptr) {
        if (current == directory) {
            return true;
        }

        current = current->getParent();
    }

    return false;
}

}

void MvCommand::execute(
    Context& context,
    const std::vector<std::string>& args,
    std::istream& in,
    std::ostream& out
) {
    enum OverwriteMode {
        OVERWRITE_DEFAULT,
        OVERWRITE_ASK,
        OVERWRITE_SKIP
    };

    OverwriteMode mode = OVERWRITE_DEFAULT;
    bool verbose = false;

    std::vector<std::string> operands;

    for (const std::string& arg : args) {
        if (arg == "-i") {
            mode = OVERWRITE_ASK;
        }
        else if (arg == "-f") {
            mode = OVERWRITE_DEFAULT;
        }
        else if (arg == "-n") {
            mode = OVERWRITE_SKIP;
        }
        else if (arg == "-v") {
            verbose = true;
        }
        else {
            operands.push_back(arg);
        }
    }

    if (operands.empty()) {
        out << "mv: missing file operand\n";
        return;
    }

    if (operands.size() == 1) {
        out << "mv: missing destination file operand after '"
            << operands[0] << "'\n";
        return;
    }

    FileSystem& fs = context.getFileSystem();

    const std::string& destination = operands.back();

    PathError destinationError;
    Node* destinationNode = fs.resolve(
        destination,
        destinationError
    );

    if (operands.size() > 2) {
        if (destinationError != PATH_OK ||
            destinationNode == nullptr ||
            !destinationNode->isDirectory()) {
            out << "mv: target '" << destination
                << "' is not a directory\n";
            return;
        }
    }

    for (std::size_t i = 0; i + 1 < operands.size(); i++) {
        const std::string& source = operands[i];

        PathError sourceError;
        Node* sourceNode = fs.resolve(source, sourceError);

        if (sourceError != PATH_OK || sourceNode == nullptr) {
            out << "mv: cannot stat '" << source
                << "': " << pathErrorText(sourceError) << '\n';
            return;
        }

        std::string sourceName = getBaseName(source);

        if (sourceNode == fs.getRoot() ||
            sourceName.empty() ||
            sourceName == "." ||
            sourceName == ".." ||
            sourceNode->getParent() == nullptr) {
            out << "mv: cannot move '" << source
                << "' to '" << destination
                << "': Device or resource busy\n";
            return;
        }
        Directory* sourceParent = sourceNode->getParent();

        std::string actualSourceName =
            sourceParent->nameOf(sourceNode);

        if (actualSourceName.empty()) {
            out << "mv: cannot stat '" << source
                << "': No such file or directory\n";
            return;
        }

        Directory* targetParent = nullptr;
        std::string targetName;
        std::string targetPath;

        PathError currentDestinationError;
        Node* currentDestination = fs.resolve(
            destination,
            currentDestinationError
        );

        if (currentDestinationError == PATH_OK &&
            currentDestination != nullptr &&
            currentDestination->isDirectory()) {

            targetParent =
                static_cast<Directory*>(currentDestination);

            targetName = actualSourceName;
            targetPath = joinPath(destination, targetName);
        }
        else {
            if (currentDestinationError == PATH_NOT_A_DIRECTORY) {
                out << "mv: cannot move '" << source
                    << "' to '" << destination
                    << "': Not a directory\n";
                return;
            }

            targetName = getBaseName(destination);
            targetPath = destination;

            if (targetName.empty() ||
                targetName == "." ||
                targetName == "..") {
                out << "mv: cannot move '" << source
                    << "' to '" << destination
                    << "': Device or resource busy\n";
                return;
            }

            std::string parentPath =
                getParentPath(destination);

            PathError parentError;
            Node* parentNode = fs.resolve(
                parentPath,
                parentError
            );

            if (parentError != PATH_OK ||
                parentNode == nullptr) {
                out << "mv: cannot move '" << source
                    << "' to '" << destination
                    << "': " << pathErrorText(parentError)
                    << '\n';
                return;
            }

            if (!parentNode->isDirectory()) {
                out << "mv: cannot move '" << source
                    << "' to '" << destination
                    << "': Not a directory\n";
                return;
            }

            targetParent =
                static_cast<Directory*>(parentNode);
        }

        Node* existingTarget = targetParent->getChild(targetName);

        if (existingTarget == sourceNode) {
            out << "mv: '" << source << "' and '"
                << destination << "' are the same file\n";
            return;
        }

        if (sourceNode->isDirectory() &&
            isInsideDirectory(
                static_cast<Directory*>(sourceNode),
                targetParent
            )) {
            out << "mv: cannot move '" << source
                << "' to a subdirectory of itself, '"
                << targetPath << "'\n";
            return;
        }

        if (existingTarget != nullptr) {
            if (sourceNode->isDirectory() &&
                !existingTarget->isDirectory()) {
                out << "mv: cannot overwrite non-directory '"
                    << targetPath << "' with directory '"
                    << source << "'\n";
                return;
            }

            if (!sourceNode->isDirectory() &&
                existingTarget->isDirectory()) {
                out << "mv: cannot overwrite directory '"
                    << targetPath << "' with non-directory\n";
                return;
            }

            if (sourceNode->isDirectory() &&
                existingTarget->isDirectory()) {
                out << "mv: cannot move '" << source
                    << "' to '" << targetPath
                    << "': Directory not empty\n";
                return;
            }

            if (mode == OVERWRITE_SKIP) {
                continue;
            }
            if (mode == OVERWRITE_ASK) {
                out << "mv: overwrite '" << targetPath << "'?";

                std::string answer;

                if (!std::getline(in, answer) ||
                    answer.empty() ||
                    (answer[0] != 'y' && answer[0] != 'Y')) {
                    continue;
                }
            }

            Node* removedTarget =
                targetParent->removeChild(targetName);

            delete removedTarget;
        }

        sourceParent->removeChild(actualSourceName);

        targetParent->addChild(targetName, sourceNode);

        if (verbose) {
            out << "renamed '" << source
                << "' -> '" << targetPath << "'\n";
        }
    }
}