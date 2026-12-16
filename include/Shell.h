#ifndef SHELL_H
#define SHELL_H

#include <map>
#include <memory>
#include <string>
#include <vector>
#include <sstream>
#include <iostream>

#include "Command.h"
#include "LsCommand.h"
#include "FileSystem.h"

class Shell {
private:
    FileSystem& fs;
    std::map<std::string, std::shared_ptr<Command> > commands;

public:
    Shell(FileSystem& file_system) : fs(file_system) {
        commands["ls"] = std::shared_ptr<Command>(
            new LsCommand()
        );
    }

    void execute_line(
        const std::string& line,
        std::istream& in,
        std::ostream& out
    ) {
        std::istringstream stream(line);
        std::string word;
        std::vector<std::string> args;

        if (!(stream >> word)) return;

        std::string command_name = word;

        while (stream >> word) {
            args.push_back(word);
        }

        std::map<std::string,
            std::shared_ptr<Command> >::iterator it =
            commands.find(command_name);

        if (it == commands.end()) {
            out << command_name << ": command not found\n";
            return;
        }

        it->second->execute(args, fs, in, out);
    }
};

#endif