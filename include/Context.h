#ifndef CONTEXT_H
#define CONTEXT_H

#include <istream>
#include <ostream>
#include "FileSystem.h"

class Context {
public:
    Context(FileSystem& fs, std::istream& in, std::ostream& out) {
        fs_ = &fs;
        in_ = &in;
        out_ = &out;
    }

    FileSystem& fs() const { return *fs_; }
    std::istream& in() const { return *in_; }
    std::ostream& out() const { return *out_; }

private:
    FileSystem* fs_;
    std::istream* in_;
    std::ostream* out_;
};

#endif