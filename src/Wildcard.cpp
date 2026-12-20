#include "Wildcard.h"

#include <algorithm>

namespace {

bool matchPattern(
    const std::string& pattern,
    std::size_t p,
    const std::string& name,
    std::size_t n
) {
    if (p == pattern.size()) {
        return n == name.size();
    }

    if (pattern[p] == '*') {
        return matchPattern(pattern, p + 1, name, n) ||
               (n < name.size() &&
                matchPattern(pattern, p, name, n + 1));
    }

    if (n == name.size()) {
        return false;
    }

    if (pattern[p] == '?') {
        return matchPattern(pattern, p + 1, name, n + 1);
    }

    if (pattern[p] == '[') {
        std::size_t close = pattern.find(']', p + 1);

        if (close == std::string::npos) {
            return name[n] == '[' &&
                   matchPattern(pattern, p + 1, name, n + 1);
        }

        std::size_t start = p + 1;
        bool negate = false;

        if (start < close && pattern[start] == '!') {
            negate = true;
            start++;
        }

        bool found = false;

        for (std::size_t i = start; i < close; i++) {
            if (name[n] == pattern[i]) {
                found = true;
                break;
            }
        }

        bool matched = negate ? !found : found;

        return matched &&
               matchPattern(pattern, close + 1, name, n + 1);
    }

    return pattern[p] == name[n] &&
           matchPattern(pattern, p + 1, name, n + 1);
}

bool matches(
    const std::string& pattern,
    const std::string& name
) {
    if (!name.empty() && name[0] == '.') {
        if (pattern.empty() || pattern[0] != '.') {
            return false;
        }
    }

    return matchPattern(pattern, 0, name, 0);
}

}

std::vector<std::string> expandWildcard(
    const std::string& argument,
    FileSystem& fs
) {
    std::size_t slash = argument.find_last_of('/');

    std::string prefix;
    std::string directoryPath;
    std::string pattern;

    if (slash == std::string::npos) {
        prefix = "";
        directoryPath = "";
        pattern = argument;
    }
    else {
        prefix = argument.substr(0, slash + 1);
        directoryPath = argument.substr(0, slash);
        pattern = argument.substr(slash + 1);

        if (directoryPath.empty()) {
            directoryPath = "/";
        }
    }

    if (pattern.find_first_of("*?[") == std::string::npos) {
        return { argument };
    }

    Directory* directory = fs.getCurrent();

    if (!directoryPath.empty()) {
        PathError error;
        Node* node = fs.resolve(directoryPath, error);

        if (error != PATH_OK ||
            node == nullptr ||
            !node->isDirectory()) {
            return { argument };
        }

        directory = static_cast<Directory*>(node);
    }

    std::vector<std::string> results;

    for (const auto& entry : directory->getChildren()) {
        const std::string& name = entry.first;

        if (matches(pattern, name)) {
            results.push_back(prefix + name);
        }
    }

    std::sort(results.begin(), results.end());

    if (results.empty()) {
        return { argument };
    }

    return results;
}