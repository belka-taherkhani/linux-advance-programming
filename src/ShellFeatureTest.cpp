#include "FileSystem.h"
#include "Context.h"
#include "Shell.h"

#include <iostream>
#include <sstream>
#include <string>

int main() {
    FileSystem fs;
    Context context(fs);
    Shell shell(context);

    std::istringstream input;
    std::ostringstream output;

    shell.executeLine("help", input, output);

    const std::string result = output.str();

    if (result.find("Available commands:") != std::string::npos &&
        result.find("nano") != std::string::npos &&
        result.find("mv") != std::string::npos) {

        std::cout << "[PASS] Help command test\n";
        output.str("");
    output.clear();

    shell.executeLine("clear", input, output);

    if (output.str().find("\033[2J\033[H") != std::string::npos) {
        std::cout << "[PASS] Clear command test\n";
    } else {
        std::cout << "[FAIL] Clear command test\n";
        return 1;
    }
        return 0;
    }

    std::cout << "[FAIL] Help command test\n";
    return 1;
}