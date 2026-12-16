
#ifndef SHELL_H
#define SHELL_H

#include <iostream>
#include <string>
#include <vector>

#include "Parser.h"
#include "ErrorHandler.h"
#include "FileSystem.h"
#include "MoveCommand.h"
#include "NanoCommand.h"

using namespace std;

class Shell {
private:
    bool running;
    FileSystem& fs;

public:
    Shell(FileSystem& filesystem) : running(true), fs(filesystem) {}

    void run() {
        string input;

        while (running) {
            cout << "linux> ";

            if (!getline(cin, input)) {
                running = false;
                break;
            }

            vector<string> parts;

            if (!Parser::parse(input, parts)) {
                ErrorHandler::showError("unclosed quotation marks");
                continue;
            }

            if (parts.empty()) continue;

            string command = parts[0];
            vector<string> args(parts.begin() + 1, parts.end());

            if (command == "exit") {
                if (args.empty()) running = false;
                else ErrorHandler::showInvalidArguments(command);
            }
            else if (command == "mv") {
                MoveCommand move(fs, args);
                move.execute();
            }
            else if (command == "nano") {
                NanoCommand nano(fs, args);
                nano.execute();
            }
            else {
                ErrorHandler::showUnknownCommand(command);
            }
        }
    }
};

#endif
