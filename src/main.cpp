#include "FileSystem.h"
#include "Context.h"
#include "Shell.h"
#include <iostream>

int main() {
    try {
        FileSystem fs;
        Context context(fs);
        Shell shell(context);
        shell.run(std::cin, std::cout);
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
    }

    return 0;
}