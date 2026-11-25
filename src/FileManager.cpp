#include "FileManager.h"
#include "FileIOException.h"
#include "Book.h"
#include "Magazine.h"
#include "Ebook.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <set>
#include <memory>
#include <filesystem>
#include <cmath>
#include <utility>

using namespace std;

namespace fs = filesystem;

namespace
{
    const fs::path ITEM_FILE = "data/items.txt";
    constexpr int MAX_ITEMS = 100;

    // Converts saved text into a numeric value
    template<class T>
    T readNumber(const string& field)
    {
        istringstream input(field);

        T value{};
        char extra;

        if (!(input >> value) || (input >> extra))
            throw FileIOException("Invalid numeric item field.");

        return value;
    }

    // Validates saved text fields
    bool validText(const string& field)
    {
        return field.find_first_not_of(" \t") != string::npos &&
               field.find_first_of("|\r\n") == string::npos;
    }

    // Reconstructs a library item from its saved record
    unique_ptr<LibraryItem> parseItem(string line)
    {
        // Supports Windows CRLF files
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty() || line.back() == '|')
            throw FileIOException("Invalid item record.");

        istringstream input(line);

        vector<string> fields;
        string field;

        while (getline(input, field, '|'))
            fields.push_back(field);

        if (fields.size() < 7)
            throw FileIOException("Incomplete item record.");

        // Reads common library item information
        int id = readNumber<int>(fields[1]);
        int available = readNumber<int>(fields[3]);
        int borrower = readNumber<int>(fields[4]);
        int due = readNumber<int>(fields[5]);

        if (id <= 0 ||
            !validText(fields[2]) ||
            (available != 0 && available != 1))
        {
            throw FileIOException("Invalid item information.");
        }

        // Validates the borrowing state
        if ((available == 1 &&
             (borrower != -1 || due != -1)) ||
            (available == 0 &&
             (borrower <= 0 || due < 0)))
        {
            throw FileIOException("Invalid borrowing state.");
        }

        unique_ptr<LibraryItem> item;

        // Restores a Book
        if (fields[0] == "BOOK" &&
            fields.size() == 7 &&
            validText(fields[6]))
        {
            item = make_unique<Book>(
                id, fields[2], fields[6]
            );
        }

        // Restores a Magazine
        else if (fields[0] == "MAGAZINE" &&
                 fields.size() == 7)
        {
            int issue = readNumber<int>(fields[6]);

            if (issue <= 0)
                throw FileIOException("Invalid magazine issue.");

            item = make_unique<Magazine>(
                id, fields[2], issue
            );
        }

        // Restores an Ebook
        else if (fields[0] == "EBOOK" &&
                 fields.size() == 9 &&
                 validText(fields[6]) &&
                 validText(fields[7]))
        {
            double size = readNumber<double>(fields[8]);

            if (!isfinite(size) || size <= 0)
                throw FileIOException("Invalid Ebook size.");

            item = make_unique<Ebook>(
                id, fields[2], fields[6],
                fields[7], size
            );
        }

        else
        {
            throw FileIOException(
                "Invalid item type or fields."
            );
        }

        // Restores saved borrowing information
        if (available == 0)
            item->borrow(borrower, due);

        return item;
    }
}

// Saves all library items
void FileManager::saveItems(const Library& lib)
{
    // Validates records before changing the saved file
    vector<string> records;

    for (int i = 0; i < lib.getItemXCount(); i++)
    {
        string record = lib.getItem(i)->toFileString();

        parseItem(record);

        records.push_back(record);
    }

    // Creates the data directory when needed
    error_code ec;

    fs::create_directories(ITEM_FILE.parent_path(), ec);

    if (ec)
        throw FileIOException("Cannot create data directory.");

    // Writes records into a temporary file
    fs::path temp = ITEM_FILE.string() + ".tmp";

    if (fs::exists(temp, ec) || ec)
    {
        throw FileIOException(
            "Temporary item file already exists or is inaccessible."
        );
    }

    ofstream file(temp);

    if (!file)
    {
        throw FileIOException(
            "Cannot create temporary item file."
        );
    }

    for (const string& record : records)
        file << record << '\n';

    file.close();

    // Checks whether writing succeeded
    if (file.fail())
    {
        fs::remove(temp, ec);

        throw FileIOException("Cannot write item data.");
    }

    // Replaces the original file after successful writing
    fs::rename(temp, ITEM_FILE, ec);

    if (ec)
    {
        fs::remove(temp, ec);

        throw FileIOException("Cannot replace items.txt.");
    }
}

// Restores all saved library items
void FileManager::loadItems(Library& lib)
{
    if (lib.getItemXCount() != 0)
    {
        throw FileIOException(
            "Load items into an empty library."
        );
    }

    ifstream file(ITEM_FILE);

    if (!file)
    {
        error_code ec;

        // Allows the first program execution
        if (!fs::exists(ITEM_FILE, ec) && !ec)
            return;

        throw FileIOException("Cannot open items.txt.");
    }

    vector<unique_ptr<LibraryItem>> pending;
    set<int> ids;

    string line;

    while (getline(file, line))
    {
        // Ignores blank lines
        if (line.find_first_not_of(" \t\r") == string::npos)
            continue;

        auto item = parseItem(line);

        // Prevents duplicate saved item IDs
        if (!ids.insert(item->getItemId()).second)
            throw FileIOException("Duplicate saved item ID.");

        // Checks library capacity
        if (pending.size() >= MAX_ITEMS)
        {
            throw FileIOException(
                "Saved items exceed library capacity."
            );
        }

        pending.push_back(std::move(item));
    }

    if (file.bad() || !file.eof())
        throw FileIOException("Cannot read item data.");

    // Transfers ownership after all records are validated
    for (auto& item : pending)
    {
        lib.addItem(item.get());
        item.release();
    }
}