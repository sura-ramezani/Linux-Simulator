#ifndef BIGDASHCOLORCOMMAND_H
#define BIGDASHCOLORCOMMAND_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>

#include "Command.h"
#include "FileSystem.h"
#include "Directory.h"
#include "File.h"

class BigDashColorCommand : public Command {
private:

    const std::string RESET = "\033[0m";
    const std::string BLUE = "\033[34m";
    const std::string GREEN = "\033[32m";
    const std::string YELLOW = "\033[33m";
    const std::string WHITE = "\033[37m";

    std::string get_color(const std::string& name, Node* node) {
        if (node->is_directory())
            return BLUE;

        if (!name.empty() && name[0] == '.')
            return YELLOW;

        if (name.size() >= 4 &&
            (name.substr(name.size() - 4) == ".cpp" ||
             name.substr(name.size() - 3) == ".py"))
            return GREEN;

        return WHITE;
    }

    void print_tree(
        Directory* dir,
        const std::string& prefix,
        std::ostream& out
    ) {
        const std::map<std::string, std::shared_ptr<Node>>& children =
            dir->get_children();

        for (std::map<std::string, std::shared_ptr<Node>>::const_iterator
             it = children.begin(); it != children.end(); ++it) {

            bool last = (++std::map<std::string,
                std::shared_ptr<Node>>::const_iterator(it) == children.end());

            Node* node = it->second.get();

            out << prefix
                << (last ? "`-- " : "|-- ");

            std::string color = get_color(it->first, node);

            out << color << it->first;

            if (node->is_directory())
                out << "/";

            out << RESET << '\n';

            if (node->is_directory()) {
                Directory* subdir = dynamic_cast<Directory*>(node);

                print_tree(
                    subdir,
                    prefix + (last ? "    " : "|   "),
                    out
                );
            }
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
            throw std::runtime_error("BigDashColor: too many arguments");

        std::string path = args.empty() ? "." : args[0];

        Node* node = fs.resolve_path(path);

        if (!node->is_directory())
            throw std::runtime_error("BigDashColor: not a directory");

        Directory* dir = dynamic_cast<Directory*>(node);

        out << BLUE << path << "/" << RESET << '\n';

        print_tree(dir, "", out);
    }
};

#endif