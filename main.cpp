
#include <iostream>
#include "include/FileSystem.h"
#include "include/Shell.h"

using namespace std;

int main() {
    cout << "Linux Simulator" << endl;

    FileSystem file_system;
    file_system.initialize();

    Shell shell(file_system);
    shell.run(cin, cout, cerr);

    return 0;
}
