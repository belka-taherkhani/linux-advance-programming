#ifndef NODE_H
#define NODE_H

class Directory;

class Node {
public:
    virtual ~Node() {}
    virtual bool isDirectory() const = 0;
    virtual int size() const = 0;

    Directory* getParent() const { return parent_; }
    void setParent(Directory* parent) { parent_ = parent; }

private:
    Directory* parent_ = nullptr;
};

#endif