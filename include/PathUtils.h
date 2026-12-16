
#ifndef PATHUTILS_H
#define PATHUTILS_H

#include <string>
#include <vector>

#include "FileSystem.h"
#include "Directory.h"
#include "Node.h"

using namespace std;

class PathUtils {
private:
    static vector<string> split_path(const string& path) {
        vector<string> parts;
        string part;

        for (int i = 0; i < path.size(); i++) {
            if (path[i] == '/') {
                if (!part.empty()) {
                    parts.push_back(part);
                    part.clear();
                }
            }
            else {
                part += path[i];
            }
        }

        if (!part.empty()) {
            parts.push_back(part);
        }

        return parts;
    }

public:
    static Directory* resolve_directory(
        FileSystem& fs, const string& path) {

        Directory* current;

        if (!path.empty() && path[0] == '/') {
            current = fs.get_root().get();
        }
        else {
            current = fs.get_current_directory();
        }

        vector<string> parts = split_path(path);

        for (int i = 0; i < parts.size(); i++) {
            if (parts[i] == ".") {
                continue;
            }

            if (parts[i] == "..") {
                if (current->get_parent() != nullptr) {
                    current = current->get_parent();
                }
                continue;
            }

            shared_ptr<Node> child =
                current->find_child(parts[i]);

            if (!child || !child->is_directory()) {
                return nullptr;
            }

            shared_ptr<Directory> dir =
                dynamic_pointer_cast<Directory>(child);

            current = dir.get();
        }

        return current;
    }

    static bool resolve_parent(
        FileSystem& fs,
        const string& path,
        Directory*& parent,
        string& name) {

        if (path.empty() || path == "/") {
            return false;
        }

        string clean = path;

        while (clean.size() > 1 && clean.back() == '/') {
            clean.pop_back();
        }

        size_t pos = clean.find_last_of('/');

        string parent_path;
        
        if (pos == string::npos) {
            parent_path = ".";
            name = clean;
        }
        else {
            parent_path = clean.substr(0, pos);

            if (parent_path.empty()) {
                parent_path = "/";
            }

            name = clean.substr(pos + 1);
        }

        if (name.empty() || name == "." || name == "..") {
            return false;
        }

        parent = resolve_directory(fs, parent_path);

        return parent != nullptr;
    }
};

#endif
