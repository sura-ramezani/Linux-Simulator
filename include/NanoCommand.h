
#ifndef NANOCOMMAND_H
#define NANOCOMMAND_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>

#include "Command.h"
#include "FileSystem.h"
#include "PathUtils.h"

using namespace std;

class NanoCommand : public Command {
private:
    FileSystem& fs;
    vector<string> args;

public:
    NanoCommand(FileSystem& filesystem, const vector<string>& arguments)
        : fs(filesystem), args(arguments) {}

    void execute() override {
        if (args.size() != 1) {
            cerr << "nano: expected one file name\n";
            return;
        }

        Directory* parent = nullptr;
        string file_name;

        if (!PathUtils::resolve_parent(fs, args[0], parent, file_name)) {
            cerr << "nano: invalid file path\n";
            return;
        }

        shared_ptr<Node> node = parent->find_child(file_name);
        shared_ptr<File> file;

        if (node) {
            file = dynamic_pointer_cast<File>(node);

            if (!file) {
                cerr << "nano: cannot edit a directory\n";
                return;
            }
        }

        string old_content = "";

        if (file) {
            old_content = file->get_content();
        }

        cout << "----- File Content -----\n";
        cout << old_content << endl;
        cout << "------------------------\n";
        cout << "Enter new content. Type :wq to save or :q! to cancel.\n";

        string new_content;
        string line;

        while (getline(cin, line)) {
            if (line == ":wq") {
                if (!file) {
                    file = make_shared<File>();
                    parent->add_child(file_name, file);
                }

                file->set_content(new_content);
                cout << "File saved.\n";
                return;
            }

            if (line == ":q!") {
                cout << "Changes discarded.\n";
                return;
            }

            new_content += line + "\n";
        }
    }
};

#endif
