#include <iostream>
#include <dirent.h>
#include <unistd.h>
#include <fstream>
#include <sstream>
#include <cstring>

using namespace std;

void myDir() {
    DIR* d = opendir(".");
    struct dirent* dir;
    if (d) {
        while ((dir = readdir(d)) != NULL) {
            cout << dir->d_name << endl;
        }
        closedir(d);
    }
}

void createFile(const string& filename) {
    ofstream file(filename);
    file.close();
    cout << "File created: " << filename << endl;
}

void inputFile(const string& filename, const string& data) {
    ofstream file(filename, ios::app);
    file << data << endl;
    file.close();
}

void renameFile(const string& oldName, const string& newName) {
    rename(oldName.c_str(), newName.c_str());
}

void deleteFile(const string& filename) {
    remove(filename.c_str());
}

void changeDir(const string& path) {
    chdir(path.c_str());
}

int main() {
    string line;

    while (true) {
        cout << ">> ";
        getline(cin, line);

        string cmd, arg1, arg2;
        stringstream ss(line);
        ss >> cmd >> arg1;
        getline(ss, arg2);

        if (cmd == "dir") myDir();
        else if (cmd == "create") createFile(arg1);
        else if (cmd == "input") inputFile(arg1, arg2);
        else if (cmd == "rename") renameFile(arg1, arg2);
        else if (cmd == "del") deleteFile(arg1);
        else if (cmd == "cd") changeDir(arg1);
        else if (cmd == "exit") break;
        else cout << "Unknown command\n";
    }
    return 0;
}
