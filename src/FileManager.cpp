
#include "FileManager.h"
#include "FileIOException.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

void FileManager::saveItems(const Library& lib) {

    ofstream file("data/items.txt");

    if (!file.is_open()) {
        throw FileIOException("Cannot open items.txt");
    }

    for (int i = 0; i < lib.getItemXCount(); i++) {

        LibraryItem* item = lib.getItem(i);

        if (item != nullptr) {
            file << item->toFileString() << '\n';
        }
    }

    if (!file.good()) {
        throw FileIOException("Error writing items.txt");
    }

    file.close();

    cout << "Items saved successfully!" << endl;
}


void FileManager::loadItems(Library& lib) {

    ifstream file("data/items.txt");

    if (!file.is_open()) {
        throw FileIOException("Cannot open items.txt");
    }

    string line;

    while (getline(file, line)) {

        if (line.empty()) {
            continue;
        }

        stringstream ss(line);

        string type;
        getline(ss, type, ',');

        int id;

        if (!(ss >> id)) {
            throw FileIOException("Invalid item ID in file");
        }

        ss.ignore();

        string title;
        getline(ss, title, ',');

        if (type == "BOOK") {

            string author;
            getline(ss, author, ',');

            int year;

            if (!(ss >> year)) {
                throw FileIOException("Invalid book year");
            }


        }

        else if (type == "MAGAZINE") {

            int issue;

            if (!(ss >> issue)) {
                throw FileIOException("Invalid magazine issue");
            }


        }

        else {
            throw FileIOException("Unknown item type: " + type);
        }
    }

    cout << "Items loaded successfully!" << endl;
}



void FileManager::saveUsers(const Library& lib) {

    ofstream file("data/users.txt");

    if (!file.is_open()) {
        throw FileIOException("Cannot open users.txt");
    }

    for (int i = 0; i < lib.getUserCount(); i++) {

        User* user = lib.getUserAt(i);

        if (user != nullptr) {
            file << user->toFileString() << '\n';
        }
    }

    if (!file.good()) {
        throw FileIOException("Error writing users.txt");
    }

    file.close();

    cout << "Users saved successfully!" << endl;
}


void FileManager::loadUsers(Library& lib) {

    ifstream file("data/users.txt");

    if (!file.is_open()) {
        throw FileIOException("Cannot open users.txt");
    }

    string line;

    while (getline(file, line)) {

        if (line.empty()) {
            continue;
        }



    }

    cout << "Users loaded successfully!" << endl;
}
