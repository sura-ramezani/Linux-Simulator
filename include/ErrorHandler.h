#ifndef ERRORHANDLER_H
#define ERRORHANDLER_H

#include <iostream>
#include <string>

using namespace std;

class ErrorHandler {
public:
    static void showError(string message) {
        cerr << "Error: " << message << endl;
    }

    static void showUnknownCommand(string command) {
        cerr << "Error: command not found: " << command << endl;
    }

    static void showInvalidArguments(string command) {
        cerr << "Error: invalid arguments for " << command << endl;
    }
};

#endif