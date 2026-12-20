#ifndef DIRECTORY_H
#define DIRECTORY_H

#include <map>
#include <string>
#include "Node.h"

class Directory : public Node {
public:
    ~Directory() {
        for (const auto& entry : children_) {
            delete entry.second;
        }
    }

    bool isDirectory() const override {
        return true;
    }

    int size() const override {
        return 4096;
    }

    void addChild(const std::string& name, Node* child) {
        std::map<std::string, Node*>::iterator it = children_.find(name);

        if (it != children_.end()) {
            if (it->second != child) {
                delete it->second;
            }
        }

        child->setParent(this);
        children_[name] = child;
    }

    Node* getChild(const std::string& name) const {
        std::map<std::string, Node*>::const_iterator it = children_.find(name);

        if (it == children_.end()) {
            return nullptr;
        }

        return it->second;
    }

    Node* removeChild(const std::string& name) {
        std::map<std::string, Node*>::iterator it = children_.find(name);

        if (it == children_.end()) {
            return nullptr;
        }

        Node* child = it->second;
        children_.erase(it);
        child->setParent(nullptr);

        return child;
    }

    const std::map<std::string, Node*>& getChildren() const {
        return children_;
    }

    std::string nameOf(const Node* child) const {
        for (const auto& entry : children_) {
            if (entry.second == child) {
                return entry.first;
            }
        }

        return "";
    }

private:
    std::map<std::string, Node*> children_;
};

#endif