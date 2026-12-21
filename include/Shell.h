
#ifndef SHELL_H
#define SHELL_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <exception>
#include "BigDashColorCommand.h"
#include "Command.h"
#include "Context.h"
#include "FileSystem.h"
#include "Parser.h"
#include "LsCommand.h"
#include "PwdCommand.h"
#include "CdCommand.h"
#include "FileCommand.h"
#include "MvCommand.h"
#include "NanoCommand.h"
#include "BigDashTreeCommand.h"

class Shell {
private:
    FileSystem& fs;
    Context context;
    std::map<std::string, std::shared_ptr<Command> > commands;
    bool running;

public:
    Shell(FileSystem& file_system)
        : fs(file_system), running(true) {

        commands["ls"] = std::shared_ptr<Command>(new LsCommand());
        commands["pwd"] = std::shared_ptr<Command>(new PwdCommand());
        commands["cd"] = std::shared_ptr<Command>(new CdCommand());
        commands["file"] = std::shared_ptr<Command>(new FileCommand());
        commands["mv"] = std::shared_ptr<Command>(new MvCommand());
        commands["nano"] = std::shared_ptr<Command>(new NanoCommand());
        commands["BigDashTree"] = std::shared_ptr<Command>(new BigDashTreeCommand());
        commands["BigDashColor"] =
        std::shared_ptr<Command>(new BigDashColorCommand());
    }

    void execute_line(
        const std::string& line,
        std::istream& in,
        std::ostream& out,
        std::ostream& err
    ) {
        std::vector<std::string> parts;

        if (!Parser::parse(line, parts)) {
            err << "bash: syntax error\n";
            return;
        }

        if (parts.empty())
            return;

        std::string command_name = parts[0];

        std::vector<std::string> args(
            parts.begin() + 1, parts.end()
        );

        if (command_name == "exit") {
            if (args.empty()) {
                running = false;
            }
            else {
                err << "exit: too many arguments\n";
            }
            return;
        }

        std::map<std::string,
            std::shared_ptr<Command> >::iterator it =
            commands.find(command_name);

        if (it == commands.end()) {
            err << "bash: " << command_name
                << ": command not found\n";
            return;
        }

        try {
            it->second->execute(args, fs, in, out);
        }
        catch (const std::exception& e) {
            err << e.what() << '\n';
        }
    }

    void run(
        std::istream& in,
        std::ostream& out,
        std::ostream& err
    ) {
        std::string input;
        running = true;

        while (running) {
            std::string path = fs.get_current_path();

            if (path == "/home/kimia") {
                path = "~";
            }
            else if (path.find("/home/kimia/") == 0) {
                path = "~" + path.substr(11);
            }

            out << context.get_username()
                << "@" << context.get_hostname()
                << ":" << path << "$ ";

            if (!std::getline(in, input)) {
                running = false;
                break;
            }

            execute_line(input, in, out, err);
        }
    }
};

#endif

