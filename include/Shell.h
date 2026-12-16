#ifndef SHELL_H
#define SHELL_H

#include <map>
#include <memory>
#include "CdCommand.h"
#include <string>
#include <vector>
#include "FileCommand.h"
#include "MvCommand.h"
#include <sstream>
#include <iostream>
#include "PwdCommand.h"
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
        commands["pwd"] = std::shared_ptr<Command>(new PwdCommand());
        commands["cd"] = std::shared_ptr<Command>(new CdCommand());
        commands["file"] = std::shared_ptr<Command>(new FileCommand());
        commands["mv"] = std::shared_ptr<Command>(new MvCommand());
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

        try {
    it->second->execute(args, fs, in, out);
}
catch (const std::exception& e) {
    out << e.what() << '\n';
}
    }
};

#endif