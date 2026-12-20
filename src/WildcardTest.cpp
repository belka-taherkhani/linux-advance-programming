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
        std::cout << "[ERROR] Lab directory not found\n";
        return 1;
    }

    fs.setCurrent(static_cast<Directory*>(lab));

    int passed = 0;
    int failed = 0;

    auto test = [&](const std::string& name,
                    const std::string& pattern,
                    const std::vector<std::string>& expected) {

        std::vector<std::string> actual =
            expandWildcard(pattern, fs);

        if (actual == expected) {
            std::cout << "[PASS] " << name << '\n';
            passed++;
        } else {
            std::cout << "[FAIL] " << name << '\n';

            std::cout << "Expected:\n";
            for (const auto& item : expected) {
                std::cout << "  " << item << '\n';
            }

            std::cout << "Actual:\n";
            for (const auto& item : actual) {
                std::cout << "  " << item << '\n';
            }

            failed++;
        }
    };

    test("All files",
         "*",
         {"Zed.txt", "a.txt", "ad12.py", "b.txt",
          "bg9x.py", "main.cpp", "name01.txt",
          "name02.py", "nameab.py", "notes.txt", "src"});

    test("TXT files",
         "*.txt",
         {"Zed.txt", "a.txt", "b.txt",
          "name01.txt", "notes.txt"});

    test("Question mark",
         "?.txt",
         {"a.txt", "b.txt"});

    test("Two question marks",
         "name??.*",
         {"name01.txt", "name02.py", "nameab.py"});

    test("Character class",
         "[ab].txt",
         {"a.txt", "b.txt"});

    test("Multiple character classes",
         "[abc][defg]??.py",
         {"ad12.py", "bg9x.py"});

    test("Negated character class",
         "[!a]*",
         {"Zed.txt", "b.txt", "bg9x.py", "main.cpp",
          "name01.txt", "name02.py", "nameab.py",
          "notes.txt", "src"});

    test("Hidden files",
         ".*",
         {".hidden"});

    test("Files inside subdirectory",
         "src/*.py",
         {"src/x.py"});

    test("Absolute directory path",
         "/home/ali/lab/*.py",
         {"/home/ali/lab/ad12.py",
          "/home/ali/lab/bg9x.py",
          "/home/ali/lab/name02.py",
          "/home/ali/lab/nameab.py"});

    test("No matching files",
         "*.xyz",
         {"*.xyz"});

    test("Argument without wildcard",
         "a.txt",
         {"a.txt"});

    test("Nonexistent directory",
         "missing/*.txt",
         {"missing/*.txt"});

    std::cout << "\n--------------------\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total: " << passed + failed << '\n';

    return failed == 0 ? 0 : 1;
}