#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <string>
#include "Directory.h"
#include "File.h"

enum PathError {
    PATH_OK,
    PATH_NOT_FOUND,
    PATH_NOT_A_DIRECTORY
};

class FileSystem {
public:
    FileSystem() {
        root_ = new Directory();

        addDir(root_, "bin");

        Directory* etc = addDir(root_, "etc");
        addFile(etc, "fstab", "/dev/sda1 / ext4 defaults 0 1\n");
        addFile(etc, "hosts", "127.0.0.1 localhost\n");
        addFile(etc, "passwd", "ali:x:1000:1000\nroot:x:0:0\n");

        Directory* home = addDir(root_, "home");
        Directory* ali = addDir(home, "ali");
        addFile(ali, ".bashrc", "# bashrc\n");
        addDir(ali, "Desktop");

        Directory* documents = addDir(ali, "Documents");
        addFile(documents, "main.cpp", "int main() {\n    return 0;\n}\n");
        addFile(documents, "notes.txt", "line 1\nline 2\nline 3\n");
        addFile(documents, "students.csv",
                "Name,Age,City\nAli,20,Tehran\nSara,22,Shiraz\nAmir,19,Tabriz\n");

        addDir(ali, "Downloads");
        addDir(ali, "Pictures");

        Directory* lab = addDir(ali, "lab");
        addFile(lab, ".hidden", "");
        addFile(lab, "Zed.txt", "");
        addFile(lab, "a.txt", "");
        addFile(lab, "ad12.py", "");
        addFile(lab, "b.txt", "");
        addFile(lab, "bg9x.py", "");
        addFile(lab, "main.cpp", "");
        addFile(lab, "name01.txt", "");
        addFile(lab, "name02.py", "");
        addFile(lab, "nameab.py", "");
        addFile(lab, "notes.txt", "");
        Directory* src = addDir(lab, "src");
        addFile(src, "x.py", "");

        Directory* milad = addDir(home, "milad");
        addDir(milad, "Downloads");
        Directory* reza = addDir(home, "reza");
        addDir(reza, "Downloads");

        Directory* rootHome = addDir(root_, "root");
        addDir(rootHome, "Downloads");

        addDir(root_, "tmp");

        Directory* usr = addDir(root_, "usr");
        addDir(usr, "bin");

        Directory* var = addDir(root_, "var");
        addDir(var, "log");

        current_ = ali;
    }

    ~FileSystem() {
        delete root_;
    }

    Directory* getRoot() const { return root_; }
    Directory* getCurrent() const { return current_; }
    void setCurrent(Directory* dir) { current_ = dir; }

    Node* resolve(const std::string& path, PathError& error) const {
        error = PATH_OK;

        Node* node = current_;
        if (!path.empty() && path[0] == '/') {
            node = root_;
        }

        int n = path.size();
        int i = 0;
        while (i < n) {
            if (path[i] == '/') {
                i++;
                continue;
            }

            int j = i;
            while (j < n && path[j] != '/') {
                j++;
            }
            std::string piece = path.substr(i, j - i);
            i = j;

            if (!node->isDirectory()) {
                error = PATH_NOT_A_DIRECTORY;
                return NULL;
            }
            Directory* dir = static_cast<Directory*>(node);

            if (piece == ".") {
                continue;
            }
            if (piece == "..") {
                if (dir->getParent() != NULL) {
                    node = dir->getParent();
                }
                continue;
            }

            Node* child = dir->getChild(piece);
            if (child == NULL) {
                error = PATH_NOT_FOUND;
                return NULL;
            }
            node = child;
        }
        return node;
    }

    std::string pathOf(const Node* node) const {
        if (node == root_) return "/";
        std::string result = "";
        const Node* cur = node;
        while (cur != root_) {
            Directory* parent = cur->getParent();
            result = "/" + parent->nameOf(cur) + result;
            cur = parent;
        }
        return result;
    }

private:
    Directory* addDir(Directory* parent, const std::string& name) {
        Directory* dir = new Directory();
        parent->addChild(name, dir);
        return dir;
    }

    void addFile(Directory* parent, const std::string& name, const std::string& content) {
        File* file = new File();
        file->setContent(content);
        parent->addChild(name, file);
    }

    Directory* root_ = NULL;
    Directory* current_ = NULL;
};

#endif