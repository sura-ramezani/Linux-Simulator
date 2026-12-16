#ifndef DIRECTORY_H
#define DIRECTORY_H

#include <map>
#include <memory>
#include <string>

#include "Node.h"

class Directory : public Node {
private:
    std::map<std::string, std::shared_ptr<Node>> children;
    Directory* parent;

public:

    std::string get_name_from_parent() const {
    if (parent == nullptr) {
        return "";
    }

    const std::map<std::string, std::shared_ptr<Node>>& siblings =
        parent->get_children();

    for (std::map<std::string, std::shared_ptr<Node>>::const_iterator it =
             siblings.begin();
         it != siblings.end(); ++it) {

        if (it->second.get() == this) {
            return it->first;
        }
    }

    return "";
}
    Directory(Directory* p = nullptr)
        : parent(p) {}

    bool is_directory() const override {
        return true;
    }

    void set_parent(Directory* p) {
        parent = p;
    }

    Directory* get_parent() const {
        return parent;
    }

    void add_child(const std::string& name, std::shared_ptr<Node> child) {
        children[name] = child;

        std::shared_ptr<Directory> dir =
            std::dynamic_pointer_cast<Directory>(child);

        if (dir) {
            dir->set_parent(this);
        }
    }

    std::shared_ptr<Node> find_child(const std::string& name) const {
        std::map<std::string, std::shared_ptr<Node>>::const_iterator it;
        it = children.find(name);

        if (it == children.end()) {
            return nullptr;
        }

        return it->second;
    }

    bool remove_child(const std::string& name) {
        std::map<std::string, std::shared_ptr<Node>>::iterator it;
        it = children.find(name);

        if (it == children.end()) {
            return false;
        }

        std::shared_ptr<Directory> dir =
            std::dynamic_pointer_cast<Directory>(it->second);

        if (dir) {
            dir->set_parent(nullptr);
        }

        children.erase(it);
        return true;
    }

    const std::map<std::string, std::shared_ptr<Node>>& get_children() const {
        return children;
    }
};

#endif