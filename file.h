#ifndef FILE_H
#define FILE_H

#include <string>
#include "Node.h"

class File : public Node {
public:
    bool isDirectory() const override { return false; }
    int size() const override { return content_.size(); }

    const std::string& getContent() const { return content_; }
    void setContent(const std::string& content) { content_ = content; }
    void append(const std::string& text) { content_ += text; }

private:
    std::string content_;
};

#endif