
#ifndef MVCOMMAND_H
#define MVCOMMAND_H

#include <vector>
#include <string>
#include <stdexcept>
#include <memory>
#include <iostream>

#include "Command.h"
#include "FileSystem.h"
#include "Directory.h"
#include "File.h"

class MvCommand : public Command {
private:
    std::string get_name(const std::string& path) {
        std::string p = path;

        while (p.size() > 1 && p[p.size() - 1] == '/')
            p.erase(p.size() - 1);

        std::size_t pos = p.find_last_of('/');

        if (pos == std::string::npos)
            return p;

        return p.substr(pos + 1);
    }

    std::string get_parent_path(const std::string& path) {
        std::string p = path;

        while (p.size() > 1 && p[p.size() - 1] == '/')
            p.erase(p.size() - 1);

        std::size_t pos = p.find_last_of('/');

        if (pos == std::string::npos)
            return ".";

        if (pos == 0)
            return "/";

        return p.substr(0, pos);
    }

    bool is_inside(Directory* parent, Directory* child) {
        Directory* current = parent;

        while (current != nullptr) {
            if (current == child)
                return true;

            current = current->get_parent();
        }

        return false;
    }

public:
    void execute(
        const std::vector<std::string>& args,
        FileSystem& fs,
        std::istream& in,
        std::ostream& out
    ) override {

        bool interactive = false;
        bool force = false;
        bool no_clobber = false;
        bool verbose = false;

        std::vector<std::string> paths;

        for (const std::string& arg : args) {
            if (arg == "-i") {
                interactive = true;
                force = false;
                no_clobber = false;
            }
            else if (arg == "-f") {
                interactive = false;
                force = true;
                no_clobber = false;
            }
            else if (arg == "-n") {
                interactive = false;
                force = false;
                no_clobber = true;
            }
            else if (arg == "-v") {
                verbose = true;
            }
            else {
                paths.push_back(arg);
            }
        }

        if (paths.empty())
            throw std::runtime_error("mv: missing file operand");

        if (paths.size() == 1)
            throw std::runtime_error(
                "mv: missing destination file operand after '" +
                paths[0] + "'"
            );

        std::string destination = paths.back();
        paths.pop_back();

        Node* destination_node = nullptr;
        bool destination_exists = true;

        try {
            destination_node = fs.resolve_path(destination);
        }
        catch (const std::exception& e) {
            if (std::string(e.what()) == "Not a directory")
                throw std::runtime_error(
                    "mv: target '" + destination + "' is not a directory"
                );

            destination_exists = false;
        }

        Directory* destination_directory = nullptr;

        if (destination_exists) {
            destination_directory =
                dynamic_cast<Directory*>(destination_node);
        }

        if (paths.size() > 1 && destination_directory == nullptr)
            throw std::runtime_error(
                "mv: target '" + destination + "' is not a directory"
            );

        for (const std::string& source : paths) {

            std::string source_name = get_name(source);

            if (source == "/" || source_name.empty() ||
                source_name == "." || source_name == "..") {
                throw std::runtime_error(
                    "mv: cannot move '" + source + "' to '" +
                    destination + "': Device or resource busy"
                );
            }

            Directory* source_parent = nullptr;
            Node* source_node = nullptr;

            try {
                source_parent =
                    fs.get_directory(get_parent_path(source));

                source_node =
                    source_parent->find_child(source_name).get();
            }
            catch (const std::exception& e) {
                throw std::runtime_error(
                    "mv: cannot stat '" + source + "': " + e.what()
                );
            }

            std::shared_ptr<Node> source_ptr =
                source_parent->find_child(source_name);

            if (!source_ptr) {
                throw std::runtime_error(
                    "mv: cannot stat '" + source +
                    "': No such file or directory"
                );
            }

            std::string target_name;
            Directory* target_parent = nullptr;
            Node* target_node = nullptr;

            if (destination_directory != nullptr) {
                target_parent = destination_directory;
                target_name = source_name;
                target_node =
                    target_parent->find_child(target_name).get();
            }
            else {
                target_name = get_name(destination);

                try {
                    target_parent =
                        fs.get_directory(get_parent_path(destination));
                }
                catch (const std::exception& e) {
                    throw std::runtime_error(
                        "mv: cannot move '" + source + "' to '" +
                        destination + "': " + e.what()
                    );
                }

                target_node =
                    target_parent->find_child(target_name).get();
            }

            std::string target_path = destination_directory != nullptr
                ? (destination == "/" ? "/" : destination + "/") + source_name
                : destination;

            if (source_node == target_node) {
                throw std::runtime_error(
                    "mv: '" + source + "' and '" +
                    target_path + "' are the same file"
                );
            }

            Directory* source_directory =
                dynamic_cast<Directory*>(source_node);

            if (source_directory &&
                is_inside(target_parent, source_directory)) {
                throw std::runtime_error(
                    "mv: cannot move '" + source +
                    "' to a subdirectory of itself, '" +
                    target_path + "'"
                );
            }

            if (target_node != nullptr) {
                Directory* target_directory =
                    dynamic_cast<Directory*>(target_node);

                if (source_directory && !target_directory) {
                    throw std::runtime_error(
                        "mv: cannot overwrite non-directory '" +
                        target_path + "' with directory '" + source + "'"
                    );
                }

                if (!source_directory && target_directory) {
                    throw std::runtime_error(
                        "mv: cannot overwrite directory '" +
                        target_path + "' with non-directory"
                    );
                }

                if (source_directory && target_directory) {
                    throw std::runtime_error(
                        "mv: cannot move '" + source + "' to '" +
                        target_path + "': Directory not empty"
                    );
                }

                if (no_clobber)
                    continue;

                if (interactive) {
                    out << "mv: overwrite '" << target_path << "'?";

                    std::string answer;

                    if (!std::getline(in, answer) ||
                        answer.empty() ||
                        (answer[0] != 'y' && answer[0] != 'Y')) {
                        continue;
                    }
                }

                target_parent->remove_child(target_name);
            }

            source_parent->remove_child(source_name);
            target_parent->add_child(target_name, source_ptr);

            if (verbose) {
                out << "renamed '" << source << "' -> '"
                    << target_path << "'\n";
            }
        }
    }
};

#endif
