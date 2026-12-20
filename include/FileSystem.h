#ifndef FILESYSTEM_H
#define FILESYSTEM_H
#include <stdexcept>
#include <memory>
#include <string>
#include <map>
#include "Directory.h"
#include "File.h"

class FileSystem {
private:
    std::shared_ptr<Directory> root;
    Directory* current_directory;

public:
   
    std::string get_current_path() const {
    if (current_directory == root.get()) {
        return "/";
    }

    std::string path = "";
    Directory* dir = current_directory;

    while (dir != nullptr && dir != root.get()) {
        path = "/" + dir->get_name_from_parent() + path;
        dir = dir->get_parent();
    }

    return path;
}
Node* resolve_path(const std::string& input_path) const {
    std::string path = input_path;

    if (path == "~") {
        path = "/home/kimia";
    }
    else if (path.size() >= 2 && path.substr(0, 2) == "~/") {
        path = "/home/kimia" + path.substr(1);
    }

    Node* current;

    if (!path.empty() && path[0] == '/') {
        current = root.get();
    }
    else {
        current = current_directory;
    }

        std::string part;
    std::size_t start = 0;

    while (start < path.size()) {
        std::size_t end = path.find('/', start);

        if (end == std::string::npos) {
            end = path.size();
        }

        part = path.substr(start, end - start);
        start = end + 1;

        if (part.empty() || part == ".") {
            continue;
        }
        Directory* dir = dynamic_cast<Directory*>(current);

if (dir == nullptr) {
    throw std::runtime_error("Not a directory");
}

if (part == "..") {
    Directory* parent = dir->get_parent();

    if (parent != nullptr) {
        current = parent;
    }

    continue;
}
std::shared_ptr<Node> child = dir->find_child(part);

if (!child) {
    throw std::runtime_error("No such file or directory");
}

current = child.get();
    }
    return current;
}
void change_directory(const std::string& path) {
    Node* result = resolve_path(path);

    Directory* dir = dynamic_cast<Directory*>(result);

    if (dir == nullptr) {
        throw std::runtime_error("Not a directory");
    }

    current_directory = dir;
}
int get_node_size(Node* node) const {
    Directory* dir = dynamic_cast<Directory*>(node);

    if (dir != nullptr) {
        return 4096;
    }

    File* file = dynamic_cast<File*>(node);

    if (file != nullptr) {
        return file->get_size();
    }

    return 0;
}
Directory* get_directory(const std::string& path) const {
    Node* node = resolve_path(path);

    Directory* dir = dynamic_cast<Directory*>(node);

    if (dir == nullptr) {
        throw std::runtime_error("Not a directory");
    }

    return dir;
}
std::map<std::string, std::shared_ptr<Node>>
list_directory(const std::string& path, bool show_all = false) const {

    Directory* dir = get_directory(path);

    std::map<std::string, std::shared_ptr<Node>> result =
        dir->get_children();

    if (show_all) {
        result["."] = std::shared_ptr<Node>();
        result[".."] = std::shared_ptr<Node>();
    }

    return result;
}
    FileSystem()
        : root(new Directory()), current_directory(root.get()) {
    }

    std::shared_ptr<Directory> get_root() const {
        return root;
    }

    Directory* get_current_directory() const {
        return current_directory;
    }

    void set_current_directory(Directory* dir) {
        current_directory = dir;
    }

    std::shared_ptr<Directory> create_directory(
        Directory* parent, const std::string& name) {

        std::shared_ptr<Directory> dir(new Directory());
        parent->add_child(name, dir);
        return dir;
    }

    void create_file(
        Directory* parent,
        const std::string& name,
        const std::string& content) {

        std::shared_ptr<File> file(new File(content));
        parent->add_child(name, file);
    }

    void initialize() {
    // پوشه های اصلی
    std::shared_ptr<Directory> bin =
        create_directory(root.get(), "bin");

    std::shared_ptr<Directory> etc =
        create_directory(root.get(), "etc");
    create_file(etc.get(), "passwd",
         "root:x:0:0\n"
         "ali:x:1000:1000\n");

    create_file(etc.get(), "hosts",
        "127.0.0.1 localhost\n");

    create_file(etc.get(), "fstab",
        "/dev/sda1 / ext4 defaults 0 1\n");    

    std::shared_ptr<Directory> home =
        create_directory(root.get(), "home");

    std::shared_ptr<Directory> root_home =
        create_directory(root.get(), "root");

    std::shared_ptr<Directory> tmp =
        create_directory(root.get(), "tmp");

    std::shared_ptr<Directory> usr =
        create_directory(root.get(), "usr");

    std::shared_ptr<Directory> var =
        create_directory(root.get(), "var");

    // پوشه kimia
    std::shared_ptr<Directory> kimia =
        create_directory(home.get(), "kimia");
     // پوشه های شخصی kimia
    std::shared_ptr<Directory> desktop =
        create_directory(kimia.get(), "Desktop");
    
    std::shared_ptr<Directory> documents =
        create_directory(kimia.get(), "Documents");
         // فایل های Documents
create_file(documents.get(), "main.cpp",
    "int main() {\n    return 0;\n}\n");

create_file(documents.get(), "notes.txt",
    "line 1\nline 2\nline 3\n");

create_file(documents.get(), "students.csv",
    "Name,Age,City\n"
    "Ali,20,Tehran\n"
    "Sara,22,Shiraz\n"
    "Amir,19,Tabriz\n");   
    
    std::shared_ptr<Directory> downloads =
         create_directory(kimia.get(), "Downloads");

    std::shared_ptr<Directory> pictures =
        create_directory(kimia.get(), "Pictures");

    std::shared_ptr<Directory> lab =
        create_directory(kimia.get(), "lab");
        // فایل های خالی پوشه lab
create_file(lab.get(), ".hidden", "");
create_file(lab.get(), "Zed.txt", "");
create_file(lab.get(), "a.txt", "");
create_file(lab.get(), "ad12.py", "");
create_file(lab.get(), "b.txt", "");
create_file(lab.get(), "bg9x.py", "");
create_file(lab.get(), "main.cpp", "");
create_file(lab.get(), "name01.txt", "");
create_file(lab.get(), "name02.py", "");
create_file(lab.get(), "nameab.py", "");
create_file(lab.get(), "notes.txt", "");

// ساخت پوشه src داخل lab
std::shared_ptr<Directory> src =
    create_directory(lab.get(), "src");

// ساخت فایل خالی x.py
create_file(src.get(), "x.py", "");

// فایل bashrc در پوشه kimia
create_file(kimia.get(), ".bashrc", "# bashrc\n");

    // پوشه های دیگر کاربران
    std::shared_ptr<Directory> milad =
        create_directory(home.get(), "milad");

    std::shared_ptr<Directory> reza =
        create_directory(home.get(), "reza");

    // زیرپوشه ها
    create_directory(usr.get(), "bin");
    create_directory(var.get(), "log");
    create_directory(root_home.get(), "Downloads");
    create_directory(milad.get(), "Downloads");
    create_directory(reza.get(), "Downloads");

    // تنظیم پوشه جاری
    current_directory = kimia.get();
}
};

#endif