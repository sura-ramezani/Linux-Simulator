#ifndef COMMAND_H
#define COMMAND_H

#include <vector>
#include <string>
#include <iostream>

#include "FileSystem.h"

class Command {
public:
    virtual ~Command() {}

    virtual void execute(
        const std::vector<std::string>& args,
        FileSystem& fs,
        std::istream& in,
        std::ostream& out
    ) = 0;
};

#endif