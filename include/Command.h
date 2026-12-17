#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <vector>
#include "Context.h"
#include "ShellError.h"

class Command {
public:
    virtual ~Command() {}

    virtual std::string name() const = 0;
    virtual void execute(const std::vector<std::string>& args, Context& ctx) = 0;

protected:
    // args را به «گزینه‌ها» و «آدرس‌ها» جدا می‌کند.
    // allowed: حرف‌های مجاز گزینه (مثلاً "la")
    // options: حرف‌های گزینه‌ی داده‌شده (مثلاً "la" برای -la)
    // paths: بقیه‌ی کلمه‌ها
    void parseArgs(const std::vector<std::string>& args,
                   const std::string& allowed,
                   std::string& options,
                   std::vector<std::string>& paths) const {
        int n = args.size();
        for (int i = 0; i < n; i++) {
            const std::string& word = args[i];
            if (word.size() > 1 && word[0] == '-') {
                for (int k = 1; k < (int)word.size(); k++) {
                    if (allowed.find(word[k]) == std::string::npos) {
                        throw ShellError(name(),
                            std::string("invalid option -- '") + word[k] + "'");
                    }
                    options += word[k];
                }
            } else {
                paths.push_back(word);
            }
        }
    }
};

#endif