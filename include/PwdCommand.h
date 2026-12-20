#ifndef PWDCOMMAND_H
#define PWDCOMMAND_H

#include <vector>
#include <string>
#include <iostream>
#include <stdexcept>

#include "Command.h"
#include "FileSystem.h"

class PwdCommand : public Command {
public:
    void execute(
        const std::vector<std::string>& args,
        FileSystem& fs,
        std::istream& in,
        std::ostream& out
    ) override {
        if (!args.empty()) {
            throw std::runtime_error("pwd: too many arguments");
        }

        out << fs.get_current_path() << '\n';
    }
};

#endif