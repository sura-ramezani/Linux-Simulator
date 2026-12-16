#ifndef CDCOMMAND_H
#define CDCOMMAND_H

#include <vector>
#include <string>
#include <stdexcept>

#include "Command.h"
#include "FileSystem.h"

class CdCommand : public Command {
public:
    void execute(
        const std::vector<std::string>& args,
        FileSystem& fs,
        std::istream& in,
        std::ostream& out
    ) override {

        if (args.size() > 1) {
            throw std::runtime_error("cd: too many arguments");
        }

        std::string path = args.empty() ? "/home/kimia" : args[0];

        try {
            fs.change_directory(path);
        }
        catch (const std::exception& e) {
            throw std::runtime_error("cd: " + path + ": " + e.what());
        }
    }
};

#endif