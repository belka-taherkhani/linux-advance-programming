#include <iostream>
#include <string>
#include "FileSystem.h"

void check(FileSystem& fs, const std::string& path) {
    PathError error;
    Node* node = fs.resolve(path, error);
    std::cout << "[" << path << "] -> ";
    if (error == PATH_NOT_FOUND) {
        std::cout << "No such file or directory\n";
    } else if (error == PATH_NOT_A_DIRECTORY) {
        std::cout << "Not a directory\n";
    } else {
        std::cout << fs.pathOf(node) << "\n";
    }
}

int main() {
    FileSystem fs;

    std::cout << "current: " << fs.pathOf(fs.getCurrent()) << "\n";

    check(fs, ".");
    check(fs, "..");
    check(fs, "../..");
    check(fs, "../../..");
    check(fs, "/");
    check(fs, "/etc/hosts");
    check(fs, "//etc///hosts");
    check(fs, "Documents/notes.txt");
    check(fs, "Documents/");
    check(fs, "lab/src/../a.txt");
    check(fs, "");
    check(fs, "nothing");
    check(fs, "Documents/notes.txt/x");
    check(fs, "Documents/nothing/x");

    PathError e;
    std::cout << "size notes.txt: " << fs.resolve("Documents/notes.txt", e)->size() << "\n";
    std::cout << "size students.csv: " << fs.resolve("Documents/students.csv", e)->size() << "\n";
    std::cout << "size main.cpp: " << fs.resolve("Documents/main.cpp", e)->size() << "\n";
    std::cout << "size passwd: " << fs.resolve("/etc/passwd", e)->size() << "\n";
    std::cout << "size hosts: " << fs.resolve("/etc/hosts", e)->size() << "\n";
    std::cout << "size fstab: " << fs.resolve("/etc/fstab", e)->size() << "\n";
    std::cout << "size .bashrc: " << fs.resolve(".bashrc", e)->size() << "\n";
}