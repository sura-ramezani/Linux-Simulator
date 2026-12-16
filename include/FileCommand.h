#ifndef FILECOMMAND_H
#define FILECOMMAND_H

#include <vector>
#include <string>
#include <stdexcept>
#include <ostream>

#include "Command.h"
#include "FileSystem.h"
#include "File.h"
#include "Directory.h"

class FileCommand : public Command {
public:
    void execute(
        const std::vector<std::string>& args,
        FileSystem& fs,
        std::istream& in,
        std::ostream& out
    ) override {

        if (args.empty()) {
            throw std::runtime_error("file: missing operand");
        }

        std::vector<std::pair<std::string, std::string>> results;

        for (const std::string& path : args) {
            Node* node = nullptr;

            try {
                node = fs.resolve_path(path);
            }
            catch (const std::exception& e) {
                throw std::runtime_error(
                    "file: cannot open '" + path + "' (" + e.what() + ")"
                );
            }

            std::string type;

            if (node->is_directory()) {
                type = "directory";
            }
            else {
                File* file = dynamic_cast<File*>(node);

                if (file->get_size() == 0) {
                    type = "empty";
                }
                else if (
    (path.size() >= 4 && path.substr(path.size() - 4) == ".cpp") ||
    (path.size() >= 2 && path.substr(path.size() - 2) == ".h")
                                                                ) {
                    type = "C++ source, ASCII text";
                }
                else {
                    type = "ASCII text";
                }
            }

            results.push_back(std::make_pair(path, type));
        }

        for (const auto& result : results) {
            out << result.first << ": " << result.second << '\n';
        }
    }
};

#endif