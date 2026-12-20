#ifndef COMMANDUTILS_H
#define COMMANDUTILS_H

#include <string>
#include <vector>
#include "Command.h"

inline void checkOptions(const std::vector<std::string>& args,
                         const std::string& allowed) {
    int n = args.size();
    for (int i = 0; i < n; i++) {
        const std::string& word = args[i];
        int len = word.size();
        if (len > 1 && word[0] == '-') {
            for (int k = 1; k < len; k++) {
                if (allowed.find(word[k]) == std::string::npos) {
                    throw ShellError(std::string("invalid option -- '") + word[k] + "'");
                }
            }
        }
    }
}

#endif