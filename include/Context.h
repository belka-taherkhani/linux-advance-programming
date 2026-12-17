#ifndef CONTEXT_H
#define CONTEXT_H

#include "FileSystem.h"
#include <string>
#include <stdexcept>

class Context {
public:
    explicit Context(FileSystem& fs) : fs_(fs) {
        PathError error;
        Node* homeNode = fs_.resolve("/home/ali", error);

        if (error != PATH_OK || homeNode == nullptr ||
            !homeNode->isDirectory()) {
            throw std::runtime_error("Home directory not found");
        }

        home_ = static_cast<Directory*>(homeNode);
    }

    FileSystem& getFileSystem() {
        return fs_;
    }

    Directory* getHome() const {
        return home_;
    }

    Directory* getCurrent() const {
        return fs_.getCurrent();
    }

    void setCurrent(Directory* dir) {
        fs_.setCurrent(dir);
    }

    std::string getCurrentPath() const {
        return fs_.pathOf(fs_.getCurrent());
    }

private:
    FileSystem& fs_;
    Directory* home_;
};

#endif