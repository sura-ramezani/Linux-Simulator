
#ifndef LSCOMMAND_H
#define LSCOMMAND_H

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <map>
#include <memory>
#include <stdexcept>

#include "FileSystem.h"
#include "Command.h"
#include "Directory.h"
#include "File.h"
#include "Wildcard.h"

class LsCommand : public Command {
private:
    struct Item {
        std::string name;
        Node* node;
    };

    void print_item(const Item& item, bool long_format,
                    std::ostream& out) {
        if (!long_format) {
            out << item.name << '\n';
            return;
        }

        char type = item.node->is_directory() ? 'd' : '-';
        File* file = dynamic_cast<File*>(item.node);

        int size = item.node->is_directory()
            ? 4096 : file->get_size();

        out << type << " " << std::setw(6) << size
            << " " << item.name << '\n';
    }

public:
    void execute(const std::vector<std::string>& args,
                 FileSystem& fs,
                 std::istream& in,
                 std::ostream& out) override {

        bool show_all = false;
        bool long_format = false;
        std::vector<std::string> paths;

        for (std::size_t i = 0; i < args.size(); i++) {
            if (args[i] == "-a") show_all = true;
            else if (args[i] == "-l") long_format = true;
            else if (args[i] == "-al" || args[i] == "-la") {
                show_all = true;
                long_format = true;
            }
            else paths.push_back(args[i]);
        }

        if (paths.empty()) paths.push_back(".");

        std::vector<Item> files;
        std::vector<std::pair<std::string, Directory*> > dirs;

        for (std::size_t i = 0; i < paths.size(); i++) {
            const std::string& path = paths[i];

            if (path.find('*') != std::string::npos ||
                path.find('?') != std::string::npos) {

                std::size_t pos = path.find_last_of('/');
                std::string parent_path = ".";
                std::string pattern = path;

                if (pos != std::string::npos) {
                    parent_path = (pos == 0) ? "/" : path.substr(0, pos);
                    pattern = path.substr(pos + 1);
                }

                Directory* parent = fs.get_directory(parent_path);
                const std::map<std::string,
                    std::shared_ptr<Node> >& children =
                    parent->get_children();

                bool found = false;

                for (std::map<std::string,
                    std::shared_ptr<Node> >::const_iterator it =
                    children.begin(); it != children.end(); ++it) {

                    if ((!show_all && !it->first.empty() &&
                         it->first[0] == '.') ||
                        !Wildcard::match(pattern, it->first)) {
                        continue;
                    }

                    files.push_back(Item{it->first, it->second.get()});
                    found = true;
                }

                if (!found) {
                    out << "ls: cannot access '" << path
                        << "': No such file or directory\n";
                    return;
                }
            }
            else {
                try {
                    Node* node = fs.resolve_path(path);

                    if (node->is_directory()) {
                        dirs.push_back(std::make_pair(
                            path, dynamic_cast<Directory*>(node)));
                    }
                    else {
                        files.push_back(Item{path, node});
                    }
                }
                catch (const std::exception& e) {
                    out << "ls: cannot access '" << path
                        << "': " << e.what() << '\n';
                    return;
                }
            }
        }

        for (std::size_t i = 0; i < files.size(); i++) {
            print_item(files[i], long_format, out);
        }

        bool printed = !files.empty();

        for (std::size_t i = 0; i < dirs.size(); i++) {
            if (paths.size() > 1) {
                if (printed) out << '\n';
                out << dirs[i].first << ":\n";
            }

            std::vector<Item> items;

            if (show_all) {
                items.push_back(Item{".", dirs[i].second});
                items.push_back(Item{"..",
                    dirs[i].second->get_parent() == nullptr
                    ? dirs[i].second
                    : dirs[i].second->get_parent()});
            }

            const std::map<std::string,
                std::shared_ptr<Node> >& children =
                dirs[i].second->get_children();

            for (std::map<std::string,
                std::shared_ptr<Node> >::const_iterator it =
                children.begin(); it != children.end(); ++it) {

                if (!show_all && !it->first.empty() &&
                    it->first[0] == '.') continue;

                items.push_back(Item{it->first, it->second.get()});
            }

            for (std::size_t j = 0; j < items.size(); j++) {
                print_item(items[j], long_format, out);
            }

            printed = true;
        }
    }
};

#endif
