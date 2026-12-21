#ifndef BIGDASHTREECOMMAND_H
#define BIGDASHTREECOMMAND_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

#include "Command.h"
#include "FileSystem.h"
#include "Directory.h"

class BigDashTreeCommand : public Command {
private:
    void print_tree(
        Directory* directory,
        const std::string& prefix,
        std::ostream& out
    ) const {
        const std::map<std::string, std::shared_ptr<Node> >& children =
            directory->get_children();

        for (std::map<std::string, std::shared_ptr<Node> >::const_iterator it =
                 children.begin(); it != children.end(); ++it) {

            Directory* child_directory =
                dynamic_cast<Directory*>(it->second.get());

            out << prefix << "|-- " << it->first;

            if (child_directory != nullptr)
                out << "/";

            out << '\n';

            if (child_directory != nullptr)
                print_tree(child_directory, prefix + "|   ", out);
        }
    }

public:
    void execute(
        const std::vector<std::string>& args,
        FileSystem& fs,
        std::istream& in,
        std::ostream& out
    ) override {
        if (args.size() > 1)
            throw std::runtime_error(
                "BigDashTree: too many arguments"
            );

        Directory* directory = nullptr;

        try {
            directory = args.empty()
                ? fs.get_current_directory()
                : fs.get_directory(args[0]);
        }
        catch (const std::exception& e) {
            throw std::runtime_error(
                "BigDashTree: " +
                (args.empty() ? std::string(".") : args[0]) +
                ": " + e.what()
            );
        }

        out << ".\n";
        print_tree(directory, "", out);
    }
};

#endif
