#ifndef WILDCARD_H
#define WILDCARD_H

#include <string>
#include <vector>
#include "FileSystem.h"

std::vector<std::string> expandWildcard(
    const std::string& argument,
    FileSystem& fs
);

#endif