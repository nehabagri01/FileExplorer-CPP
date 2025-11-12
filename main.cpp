#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;
using namespace std;

// ✅ Function to list files and folders in the current directory
void listFiles(const fs::path &p) {
    cout << "\nContents of Directory: " << p << endl;
    try {
        for (auto &entry : fs::directory_iterator(p)) {
            if (entry.is_directory())
                cout << "[DIR]  " << entry.path().filename().string() << endl;
            else
                cout << "[FILE] " << entry.path().filename().string() << endl;
        }
    } catch (const fs::filesystem_error &e) {
        cout << "Error accessing directory: " << e.what() << endl;
    }
}

// ✅ Function to view a text file
void viewFile(const fs::path &filePath) {
    if (!fs::exists(filePath)) {
        cout << "File does not exist!\n";
        return;
    }

    ifstream in(filePath);
    if (!in) {
        cout << "Cannot open file for reading.\n";
        return;
    }

    cout << "\n--- Contents of " << filePath.filename().string() << " ---\n";
    string line;
    int lineNum = 1;
    while (getline(in, line))
        cout << lineNum++ << ": " << line << endl;
    cout << "--------------------------------------\n";
}

// ✅ Function to create a new file
void createFile(const fs::path &filePath) {
    ofstream out(filePath);
    if (!out) {
        cout << "Error creating file.\n";
        return;
    }
    cout << "File created successfully: " << filePath << endl;
}

// ✅ Function to delete a file
void deleteFile(const fs::path &filePath) {
    if (fs::exists(filePath)) {
        fs::remove(filePath);
        cout << "File deleted: " << filePath << endl;
    } else {
        cout << "File not found!\n";
    }
}

// ✅ Function to change directory
fs::path changeDirectory(const fs::path &currentDir) {
    cout << "Enter directory name (.. for parent): ";
    string dir;
    cin >> dir;

    fs::path newPath = currentDir / dir;

    if (dir == "..") {
        return currentDir.parent_path();
    } else if (fs::exists(newPath) && fs::is_directory(newPath)) {
        return fs::canonical(newPath);
    } else {
        cout << "Directory not found!\n";
        return currentDir;
    }
}

// ✅ Main File Explorer logic
void runFileExplorer() {
    fs::path currentDir = fs::current_path();

    while (true) {
        cout << "\n===== Simple File Explorer =====\n";
        cout << "Current Directory: " << currentDir << endl;
        cout << "1. List Files\n2. Change Directory\n3. View File\n4. Create File\n5. Delete File\n6. Exit\n";
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;

        if (choice == 1) {
            listFiles(currentDir);
        } else if (choice == 2) {
            currentDir = changeDirectory(currentDir);
        } else if (choice == 3) {
            cout << "Enter filename to view: ";
            string file;
            cin >> file;
            viewFile(currentDir / file);
        } else if (choice == 4) {
            cout << "Enter filename to create: ";
            string file;
            cin >> file;
            createFile(currentDir / file);
        } else if (choice == 5) {
            cout << "Enter filename to delete: ";
            string file;
            cin >> file;
            deleteFile(currentDir / file);
        } else if (choice == 6) {
            cout << "Exiting File Explorer...\n";
            break;
        } else {
            cout << "Invalid choice! Try again.\n";
        }
    }
}

// ✅ Program Entry Point
int main() {
    runFileExplorer();
    return 0;
}