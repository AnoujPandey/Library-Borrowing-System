#include "FileManager.h"
#include "FileIOException.h"
#include "Book.h"
#include "Magazine.h"
#include "Ebook.h"

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <memory>
#include <filesystem>
#include <cmath>

using namespace std;

namespace fs = filesystem;

namespace {

    const fs::path ITEM_FILE = "data/items.txt";
    const int MAX_ITEMS = 100;

    // Convert string into a number
    template <typename T>
    T readNumber(const string& text) {

        stringstream ss(text);
        T value{};
        char extra;

        if (!(ss >> value) || (ss >> extra)) {
            throw FileIOException("Invalid number: " + text);
        }

        return value;
    }

    // Validate text fields
    bool validText(const string& text) {

        return text.find_first_not_of(" \t") != string::npos
            && text.find_first_of("|\r\n") == string::npos;
    }

    // Convert a saved record into a library item
    unique_ptr<LibraryItem> parseItem(string line) {

        // Handle Windows line endings
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (line.empty() || line.back() == '|') {
            throw FileIOException("Invalid item record.");
        }

        stringstream ss(line);
        vector<string> fields;
        string field;

        while (getline(ss, field, '|')) {
            fields.push_back(field);
        }

        if (fields.size() < 7) {
            throw FileIOException("Incomplete item record.");
        }

        string type = fields[0];
        int id = readNumber<int>(fields[1]);
        string title = fields[2];
        int available = readNumber<int>(fields[3]);
        int borrower = readNumber<int>(fields[4]);
        int dueDay = readNumber<int>(fields[5]);

        // Validate common information
        if (id <= 0 || !validText(title)) {
            throw FileIOException("Invalid item information.");
        }

        if (available != 0 && available != 1) {
            throw FileIOException("Invalid availability.");
        }

        // Validate borrowing information
        if (available == 1 &&
            (borrower != -1 || dueDay != -1)) {

            throw FileIOException("Invalid available item state.");
        }

        if (available == 0 &&
            (borrower <= 0 || dueDay < 0)) {

            throw FileIOException("Invalid borrowing state.");
        }

        unique_ptr<LibraryItem> item;

        // Create Book object
        if (type == "BOOK") {

            if (fields.size() != 7 || !validText(fields[6])) {
                throw FileIOException("Invalid book record.");
            }

            item = make_unique<Book>(
                id, title, fields[6]
            );
        }

        // Create Magazine object
        else if (type == "MAGAZINE") {

            if (fields.size() != 7) {
                throw FileIOException("Invalid magazine record.");
            }

            int issue = readNumber<int>(fields[6]);

            if (issue <= 0) {
                throw FileIOException("Invalid magazine issue.");
            }

            item = make_unique<Magazine>(
                id, title, issue
            );
        }

        // Create Ebook object
        else if (type == "EBOOK") {

            if (fields.size() != 9 ||
                !validText(fields[6]) ||
                !validText(fields[7])) {

                throw FileIOException("Invalid ebook record.");
            }

            double size = readNumber<double>(fields[8]);

            if (!isfinite(size) || size <= 0) {
                throw FileIOException("Invalid ebook size.");
            }

            item = make_unique<Ebook>(
                id, title, fields[6], fields[7], size
            );
        }

        else {
            throw FileIOException("Unknown item type: " + type);
        }

        // Restore borrowing information
        if (available == 0) {
            item->borrow(borrower, dueDay);
        }

        return item;
    }
}


// Save all library items
void FileManager::saveItems(const Library& lib) {

    vector<string> records;
    set<int> ids;

    // Validate items before saving
    for (int i = 0; i < lib.getItemXCount(); i++) {

        LibraryItem* item = lib.getItem(i);

        if (item == nullptr) {
            throw FileIOException("Invalid item pointer.");
        }

        if (!ids.insert(item->getItemId()).second) {
            throw FileIOException("Duplicate item ID.");
        }

        string record = item->toFileString();

        parseItem(record);

        records.push_back(record);
    }

    error_code ec;

    // Create data folder
    fs::create_directories("data", ec);

    if (ec) {
        throw FileIOException("Cannot create data folder.");
    }

    fs::path tempFile = "data/items.txt.tmp";

    // Protect an existing temporary file
    if (fs::exists(tempFile, ec) || ec) {
        throw FileIOException("Temporary file already exists or is inaccessible.");
    }

    ofstream file(tempFile);

    if (!file.is_open()) {
        throw FileIOException("Cannot open temporary item file.");
    }

    // Write all records
    for (const string& record : records) {
        file << record << '\n';
    }

    file.close();

    if (file.fail()) {

        fs::remove(tempFile, ec);

        throw FileIOException("Error writing item data.");
    }

    // Replace original file after successful writing
    fs::rename(tempFile, ITEM_FILE, ec);

    if (ec) {

        fs::remove(tempFile, ec);

        throw FileIOException("Cannot replace items.txt.");
    }
}


// Load all library items
void FileManager::loadItems(Library& lib) {

    if (lib.getItemXCount() != 0) {
        throw FileIOException("Library must be empty before loading.");
    }

    ifstream file(ITEM_FILE);

    if (!file.is_open()) {

        error_code ec;

        // Allow first execution without saved data
        if (!fs::exists(ITEM_FILE, ec) && !ec) {
            return;
        }

        throw FileIOException("Cannot open items.txt.");
    }

    vector<unique_ptr<LibraryItem>> pendingItems;
    set<int> ids;

    string line;

    while (getline(file, line)) {

        // Skip empty lines
        if (line.find_first_not_of(" \t\r") == string::npos) {
            continue;
        }

        auto item = parseItem(line);

        // Check duplicate IDs
        if (!ids.insert(item->getItemId()).second) {
            throw FileIOException("Duplicate saved item ID.");
        }

        // Check library capacity
        if (pendingItems.size() >= MAX_ITEMS) {
            throw FileIOException("Library capacity exceeded.");
        }

        pendingItems.push_back(std::move(item));
    }

    if (file.bad() || !file.eof()) {
        throw FileIOException("Error reading items.txt.");
    }

    // Add items after all records are validated
    for (auto& item : pendingItems) {

        lib.addItem(item.get());

        item.release();
    }
}