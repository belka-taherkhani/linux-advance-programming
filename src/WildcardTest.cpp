#include "Wildcard.h"

#include <iostream>
#include <string>
#include <vector>

int main() {
    FileSystem fs;
    PathError error;
Node* lab = fs.resolve("/home/ali/lab", error);

if (error != PATH_OK || lab == nullptr ||
    !lab->isDirectory()) {
    std::cout << "Lab directory not found\n";
    return 1;
}

fs.setCurrent(static_cast<Directory*>(lab));

    std::vector<std::string> tests = {
        "*",
        "*.txt",
        "*.*",
        "name??.*",
        "[abc][defg]??.py",
        "[!a]*",
        ".*",
        "src/*.py",
        "*.xyz"
    };

    for (const std::string& pattern : tests) {
        std::vector<std::string> results =
            expandWildcard(pattern, fs);

        std::cout << "Pattern: " << pattern << '\n';

        for (const std::string& result : results) {
            std::cout << "  " << result << '\n';
        }

        std::cout << "--------------------\n";
    }

    return 0;
}