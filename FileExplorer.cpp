#include "FileExplorer.h"
#include <filesystem>
#include <iostream>
#include <fstream>

namespace fs = std::filesystem;
using std::cout;
using std::cin;
using std::endl;
using std::string;

static void listDir(const fs::path &p) {
    cout << "Contents of: " << p << endl;
    try {
        for (auto &entry : fs::directory_iterator(p)) {
            cout << (entry.is_directory() ? "[D] " : "[F] ") << entry.path().filename().string() << endl;
        }
    } catch (const std::exception &e) {
        cout << "Error listing directory: " << e.what() << endl;
    }
}

static void viewFile(const fs::path &p) {
    if (!fs::exists(p) || fs::is_directory(p)) {
        cout << "File does not exist or is a directory.\n";
        return;
    }
    std::ifstream in(p);
    if (!in) { cout << "Unable to open file.\n"; return; }
    string line;
    int lineno = 1;
    while (std::getline(in, line)) {
        cout << lineno++ << ": " << line << endl;
    }
}

static void createFile(const fs::path &p) {
    std::ofstream out(p);
    if (!out) { cout << "Unable to create file.\n"; return; }
    cout << "File created: " << p << endl;
}

static void deleteFile(const fs::path &p) {
    try {
        if (fs::exists(p)) {
            fs::remove(p);
            cout << "Deleted: " << p << endl;
        } else cout << "Path does not exist.\n";
    } catch (const std::exception &e) {
        cout << "Error deleting: " << e.what() << endl;
    }
}

void runFileExplorer() {
    fs::path cwd = fs::current_path();
    while (true) {
        cout << "\nMini File Explorer - Current dir: " << cwd << "\n";
        cout << "1) List\n2) Change Dir\n3) View File\n4) Create File\n5) Delete File\n6) Back to Main Menu\nChoose: ";
        int ch; if (!(cin >> ch)) { cin.clear(); cin.ignore(10000,'\n'); continue; }
        if (ch == 1) { listDir(cwd); }
        else if (ch == 2) {
            cout << "Enter directory: ";
            string d; cin >> d;
            fs::path np = cwd / d;
            if (fs::exists(np) && fs::is_directory(np)) cwd = fs::canonical(np);
            else cout << "Directory not found.\n";
        } else if (ch == 3) {
            cout << "Enter filename: "; string f; cin >> f;
            viewFile(cwd / f);
        } else if (ch == 4) {
            cout << "Enter filename to create: "; string f; cin >> f;
            createFile(cwd / f);
        } else if (ch == 5) {
            cout << "Enter filename to delete: "; string f; cin >> f;
            deleteFile(cwd / f);
        } else if (ch == 6) break;
        else cout << "Invalid option.\n";
    }
}