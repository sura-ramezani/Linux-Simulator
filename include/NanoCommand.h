

#ifndef NANOCOMMAND_H
#define NANOCOMMAND_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

#include "Command.h"
#include "FileSystem.h"
#include "File.h"
#include "Directory.h"

class NanoCommand : public Command {
private:
    std::string get_name(const std::string& path) {
        std::string p = path;

        while (p.size() > 1 && p.back() == '/')
            p.pop_back();

        std::size_t pos = p.find_last_of('/');

        if (pos == std::string::npos)
            return p;

        return p.substr(pos + 1);
    }

    std::string get_parent_path(const std::string& path) {
        std::size_t pos = path.find_last_of('/');

        if (pos == std::string::npos)
            return ".";

        if (pos == 0)
            return "/";

        return path.substr(0, pos);
    }

public:
    void execute(
        const std::vector<std::string>& args,
        FileSystem& fs,
        std::istream& in,
        std::ostream& out
    ) override {

        if (args.size() != 1)
            throw std::runtime_error("nano: expected one file name");

        std::string path = args[0];

        if (path.empty() || path.back() == '/' ||
            get_name(path) == "." || get_name(path) == "..") {
            throw std::runtime_error("nano: invalid file path");
        }

        std::string name = get_name(path);
        Directory* parent = nullptr;

        try {
            parent = fs.get_directory(get_parent_path(path));
        }
        catch (const std::exception& e) {
            throw std::runtime_error(
                "nano: cannot open '" + path + "': " + e.what()
            );
        }

        std::shared_ptr<Node> node = parent->find_child(name);
        std::shared_ptr<File> file;

        if (node) {
            file = std::dynamic_pointer_cast<File>(node);

            if (!file)
                throw std::runtime_error("nano: cannot edit a directory");
        }

        if (file) {
            out << file->get_content();
            if (!file->get_content().empty() &&
                file->get_content().back() != '\n')
                out << '\n';
        }

        out << "Enter new content. Type :wq to save or :q! to cancel.\n";

        std::string content;
        std::string line;

        while (std::getline(in, line)) {
            if (line == ":wq") {
                if (file) {
                    file->set_content(content);
                }
                else {
                    fs.create_file(parent, name, content);
                }

                out << "File saved.\n";
                return;
            }

            if (line == ":q!") {
                out << "Changes discarded.\n";
                return;
            }

            content += line + "\n";
        }

        out << "Input ended. Changes not saved.\n";
    }
};

#endif
