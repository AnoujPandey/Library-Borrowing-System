#ifdef NDEBUG
#undef NDEBUG
#endif

#include "FileManager.h"
#include "FileIOException.h"
#include "Book.h"
#include "Magazine.h"
#include "Ebook.h"
#include <cassert>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <chrono>
#include <iterator>
#include <memory>
#include <stdexcept>

using namespace std;

namespace fs = filesystem;

// Creates an isolated working directory for testing
class TestDirectory
{
private:
    fs::path original;
    fs::path temporary;

public:
    TestDirectory()
        : original(fs::current_path())
    {
        auto stamp = chrono::steady_clock::now()
                         .time_since_epoch().count();

        for (int i = 0; i < 100; i++)
        {
            temporary = fs::temp_directory_path() /
                        ("lbs-file-test-" +
                         to_string(stamp) + "-" +
                         to_string(i));

            if (fs::create_directory(temporary))
            {
                fs::current_path(temporary);
                return;
            }
        }

        throw runtime_error(
            "Cannot create test directory."
        );
    }

    ~TestDirectory()
    {
        error_code ec;

        fs::current_path(original, ec);

        if (!ec)
            fs::remove_all(temporary, ec);
    }
};

// Reads the saved item file
string readItems()
{
    ifstream file("data/items.txt", ios::binary);

    assert(file.is_open());

    return string(
        istreambuf_iterator<char>(file),
        istreambuf_iterator<char>()
    );
}

// Writes test records
void writeItems(const string& records)
{
    ofstream file("data/items.txt", ios::binary);

    file << records;
    file.close();

    assert(!file.fail());
}

// Verifies that invalid files are rejected
void expectLoadFailure(FileManager& manager)
{
    Library lib;
    bool caught = false;

    try
    {
        manager.loadItems(lib);
    }
    catch (const FileIOException&)
    {
        caught = true;
    }

    assert(caught);

    // No partially loaded items should remain
    assert(lib.getItemXCount() == 0);
}

int main()
{
    TestDirectory directory;

    FileManager manager;
    Library lib;

    // Test 1: First execution without an item file
    manager.loadItems(lib);

    assert(lib.getItemXCount() == 0);

    // Test 2: Create all three item types
    auto book = make_unique<Book>(
        1, "Clean Code", "Robert Martin"
    );

    auto magazine = make_unique<Magazine>(
        2, "Science Today", 12
    );

    auto ebook = make_unique<Ebook>(
        3, "C++ Basics", "John", "PDF", 5.5
    );

    // Test 3: Set borrowed item information
    book->borrow(101, 21000);
    magazine->borrow(102, 21001);

    lib.addItem(book.get());
    book.release();

    lib.addItem(magazine.get());
    magazine.release();

    lib.addItem(ebook.get());
    ebook.release();

    assert(lib.getItemXCount() == 3);

    // Test 4: Save library items
    manager.saveItems(lib);

    assert(fs::exists("data/items.txt"));

    string originalRecords = readItems();

    // Test 5: Restore saved items
    Library restored;

    manager.loadItems(restored);

    assert(restored.getItemXCount() == 3);

    // Test 6: Verify restored object types
    Book* restoredBook = dynamic_cast<Book*>(
        restored.searchItem(1)
    );

    Magazine* restoredMagazine =
        dynamic_cast<Magazine*>(
            restored.searchItem(2)
        );

    Ebook* restoredEbook = dynamic_cast<Ebook*>(
        restored.searchItem(3)
    );

    assert(restoredBook != nullptr);
    assert(restoredMagazine != nullptr);
    assert(restoredEbook != nullptr);

    // Test 7: Verify Book information
    assert(restoredBook->getTitle() == "Clean Code");
    assert(restoredBook->getAuthor() == "Robert Martin");
    assert(!restoredBook->isAvailable());
    assert(restoredBook->getBorrowedBy() == 101);
    assert(restoredBook->getDueDay() == 21000);

    // Test 8: Verify Magazine information
    assert(restoredMagazine->getIssueNumber() == 12);
    assert(!restoredMagazine->isAvailable());
    assert(restoredMagazine->getBorrowedBy() == 102);
    assert(restoredMagazine->getDueDay() == 21001);

    // Test 9: Verify Ebook information
    assert(restoredEbook->getAuthor() == "John");
    assert(restoredEbook->getFileFormat() == "PDF");
    assert(restoredEbook->getFileSizeMB() == 5.5);
    assert(restoredEbook->isAvailable());
    assert(restoredEbook->getBorrowedBy() == -1);
    assert(restoredEbook->getDueDay() == -1);

    // Test 10: Verify identical serialization after loading
    manager.saveItems(restored);

    assert(readItems() == originalRecords);

    // Test 11: Reject loading into a nonempty library
    bool caught = false;

    try
    {
        manager.loadItems(restored);
    }
    catch (const FileIOException&)
    {
        caught = true;
    }

    assert(caught);
    assert(restored.getItemXCount() == 3);

    // Test 12: Reject corrupted item records
    writeItems(
        originalRecords +
        "BOOK|4|Invalid|1|-1|-1\n"
    );

    expectLoadFailure(manager);

    // Test 13: Reject duplicate item IDs
    writeItems(
        originalRecords +
        "BOOK|1|Duplicate|1|-1|-1|Author\n"
    );

    expectLoadFailure(manager);

    // Test 14: Reject inconsistent borrowing state
    writeItems(
        "BOOK|1|Invalid|0|-1|-1|Author\n"
    );

    expectLoadFailure(manager);

    // Test 15: Reject invalid Ebook size
    writeItems(
        "EBOOK|1|Invalid|1|-1|-1|Author|PDF|-5\n"
    );

    expectLoadFailure(manager);

    // Test 16: Simulate temporary-file creation failure
    writeItems(originalRecords);

    assert(fs::create_directory(
        "data/items.txt.tmp"
    ));

    Library emptyLibrary;
    caught = false;

    try
    {
        manager.saveItems(emptyLibrary);
    }
    catch (const FileIOException&)
    {
        caught = true;
    }

    assert(caught);

    // Test 17: Original data must remain unchanged
    assert(readItems() == originalRecords);

    fs::remove("data/items.txt.tmp");

    // Test 18: Recovery after file-operation failure
    manager.saveItems(lib);

    assert(readItems() == originalRecords);

    cout << "All FileManager tests passed!" << endl;

    return 0;
}