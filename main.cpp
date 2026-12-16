

#include <iostream>
#include <memory>
#include <stdexcept>
#include <map>
#include <string>
#include <iomanip>
#include "include/Shell.h"
#include "include/Node.h"
#include "include/Context.h"
#include "include/Command.h"
#include "include/FileSystem.h"
#include "include/File.h"
#include "include/Directory.h"

using namespace std;

void print_ls(Directory* dir, bool show_all = false,
              bool long_format = false) {

    if (show_all && long_format) {
        cout << "d " << setw(6) << 4096 << " ." << endl;
        cout << "d " << setw(6) << 4096 << " .." << endl;
    }
    else if (show_all) {
        cout << "." << endl;
        cout << ".." << endl;
    }

    const map<string, shared_ptr<Node>>& children =
        dir->get_children();

    for (map<string, shared_ptr<Node>>::const_iterator it =
             children.begin();
         it != children.end(); ++it) {

        if (!show_all && !it->first.empty() &&
            it->first[0] == '.') {
            continue;
        }

        if (long_format) {
            char type = it->second->is_directory() ? 'd' : '-';

            int size = 0;

            if (type == 'd') {
                size = 4096;
            }
            else {
                File* file = dynamic_cast<File*>(it->second.get());
                size = file->get_size();
            }

            cout << type << " " << setw(6) << size
                 << " " << it->first << endl;
        }
        else {
            cout << it->first << endl;
        }
    }
}

int main() {
    cout << "========== Linux Simulator Tests ==========" << endl;

    Context context;
    FileSystem file_system;
    file_system.initialize();

    // 1. Find directory
    cout << "\n1. Find directory:" << endl;
    Node* dir = file_system.resolve_path("/home/kimia");
    cout << (dir->is_directory() ? "PASS" : "FAIL") << endl;

    // 2. Find file
    cout << "\n2. Find file:" << endl;
    Node* file = file_system.resolve_path(
        "/home/kimia/Documents/main.cpp"
    );
    cout << (!file->is_directory() ? "PASS" : "FAIL") << endl;

    // 3. Parent directory
    cout << "\n3. Parent directory:" << endl;
    Directory* home = dynamic_cast<Directory*>(dir);
    cout << (home->get_parent() != nullptr ? "PASS" : "FAIL") << endl;

    // 4. Current directory
    cout << "\n4. Current directory:" << endl;
    cout << (file_system.get_current_directory() != nullptr
             ? "PASS" : "FAIL") << endl;

    // 5. Root children count
    cout << "\n5. Root children count:" << endl;
    cout << file_system.get_root()->get_children().size() << endl;

    // 6. Current path
    cout << "\n6. Current path:" << endl;
    cout << file_system.get_current_path() << endl;

    // 7. Special paths
    cout << "\n7. Special paths:" << endl;
    cout << file_system.resolve_path(".")->is_directory() << endl;
    cout << file_system.resolve_path("..")->is_directory() << endl;
    cout << file_system.resolve_path("~")->is_directory() << endl;
    cout << file_system.resolve_path(
        "~/Documents/main.cpp"
    )->is_directory() << endl;
    cout << file_system.resolve_path(
        "/home//kimia/Documents/"
    )->is_directory() << endl;

    // 8. Invalid paths
    cout << "\n8. Invalid paths:" << endl;

    try {
        file_system.resolve_path("/home/kimia/unknown");
        cout << "FAIL" << endl;
    }
    catch (const exception& e) {
        cout << "PASS: " << e.what() << endl;
    }

    try {
        file_system.resolve_path(
            "/home/kimia/Documents/main.cpp/test"
        );
        cout << "FAIL" << endl;
    }
    catch (const exception& e) {
        cout << "PASS: " << e.what() << endl;
    }

    // 9. Change directory
    cout << "\n9. Change directory:" << endl;
    file_system.change_directory("Documents");
    cout << file_system.get_current_path() << endl;

    file_system.change_directory("..");
    cout << file_system.get_current_path() << endl;

    // 10. Node sizes
    cout << "\n10. Node sizes:" << endl;

    Node* documents = file_system.resolve_path(
        "/home/kimia/Documents"
    );

    Node* main_file = file_system.resolve_path(
        "/home/kimia/Documents/main.cpp"
    );

    cout << "Directory: "
         << file_system.get_node_size(documents) << endl;

    cout << "File: "
         << file_system.get_node_size(main_file) << endl;

    // 11. Get directory contents
    cout << "\n11. Documents children:" << endl;

    Directory* docs = file_system.get_directory(
        "/home/kimia/Documents"
    );

    const map<string, shared_ptr<Node>>& children =
        docs->get_children();

    for (map<string, shared_ptr<Node>>::const_iterator it =
             children.begin();
         it != children.end(); ++it) {

        cout << it->first << endl;
    }
// 12. ls tests
cout << "\n12. ls tests:" << endl;

cout << "\nNormal ls:" << endl;

map<string, shared_ptr<Node>> items =
    file_system.list_directory("/home/kimia/Documents");

for (map<string, shared_ptr<Node>>::const_iterator it = items.begin();
     it != items.end(); ++it) {
    cout << it->first << endl;
}

cout << "\nls -a:" << endl;

items = file_system.list_directory(
    "/home/kimia/lab", true
);

for (map<string, shared_ptr<Node>>::const_iterator it = items.begin();
     it != items.end(); ++it) {
    cout << it->first << endl;
}

// 13. ls -l
cout << "\n13. ls -l:" << endl;

print_ls(
    file_system.get_directory("/home/kimia/Documents"),
    false,
    true
);

// 14. ls -a -l
cout << "\n14. ls -a -l:" << endl;

print_ls(
    file_system.get_directory("/home/kimia/lab"),
    true,
    true
);

Shell shell(file_system);

shell.execute_line("ls", cin, cout);
shell.execute_line("ls -a", cin, cout);
shell.execute_line("ls -l Documents", cin, cout);
shell.execute_line("ls -al lab", cin, cout);

    cout << "\n========== Tests Finished ==========" << endl;

    return 0;
}
