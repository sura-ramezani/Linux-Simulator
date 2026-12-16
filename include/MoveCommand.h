
#ifndef MOVECOMMAND_H
#define MOVECOMMAND_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>

#include "Command.h"
#include "FileSystem.h"
#include "PathUtils.h"
#include "Directory.h"
#include "File.h"

using namespace std;

class MoveCommand : public Command {
private:
    FileSystem& fs;
    vector<string> args;
    bool verbose;

public:
    MoveCommand(FileSystem& filesystem,
                const vector<string>& arguments)
        : fs(filesystem), args(arguments), verbose(false) {
    }

    void execute() override {
        int start = 0;

        if (!args.empty() && args[0] == "-v") {
            verbose = true;
            start = 1;
        }

        if (args.size() - start != 2) {
            cerr << "mv: expected one source and one destination\n";
            return;
        }

        string source = args[start];
        string destination = args[start + 1];

        Directory* source_parent = nullptr;
        string source_name;

        if (!PathUtils::resolve_parent(
                fs, source, source_parent, source_name)) {
            cerr << "mv: invalid source path\n";
            return;
        }

        shared_ptr<Node> source_node =
            source_parent->find_child(source_name);

        if (!source_node) {
            cerr << "mv: source does not exist\n";
            return;
        }

        Directory* destination_parent = nullptr;
        string destination_name;

        Directory* existing_directory =
            PathUtils::resolve_directory(fs, destination);

        if (existing_directory) {
            destination_parent = existing_directory;
            destination_name = source_name;
        }
        else {
            if (!PathUtils::resolve_parent(
                    fs, destination,
                    destination_parent, destination_name)) {
                cerr << "mv: invalid destination path\n";
                return;
            }
        }

        if (source_parent == destination_parent &&
            source_name == destination_name) {
            return;
        }

        shared_ptr<Node> old_destination =
            destination_parent->find_child(destination_name);

        if (old_destination) {
            if (source_node->is_directory() !=
                old_destination->is_directory()) {
                cerr << "mv: cannot overwrite different file types\n";
                return;
            }

            shared_ptr<Directory> old_dir =
                dynamic_pointer_cast<Directory>(old_destination);

            if (old_dir && !old_dir->get_children().empty()) {
                cerr << "mv: destination directory is not empty\n";
                return;
            }
        }

        shared_ptr<Directory> source_dir =
            dynamic_pointer_cast<Directory>(source_node);

        if (source_dir) {
            Directory* current = destination_parent;

            while (current != nullptr) {
                if (current == source_dir.get()) {
                    cerr << "mv: cannot move a directory into itself\n";
                    return;
                }

                current = current->get_parent();
            }
        }

        if (old_destination) {
            destination_parent->remove_child(destination_name);
        }

        source_parent->remove_child(source_name);

        destination_parent->add_child(destination_name, source_node);

        if (verbose) {
            cout << "moved '" << source
                 << "' to '" << destination << "'\n";
        }
    }
};

#endif
