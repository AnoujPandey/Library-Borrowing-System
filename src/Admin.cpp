#include "Admin.h"
#include "Library.h"
#include "MenuInput.h"
#include "ItemNotFoundException.h"
#include "Book.h"
#include "Magazine.h"
#include "Ebook.h"
#include <iostream>
#include <memory>
#include <exception>

using namespace std;

// Constructor stores admin information
Admin::Admin(int id, const string& n,
             const string& user, const string& pass)
    : User(id, n, user, pass)
{
}

// Adds a Book, Magazine or Ebook
void Admin::addItem(Library& lib, int choice)
{
    int id;

    if (!MenuInput::number("Item ID: ", id))
        return;

    if (id <= 0)
    {
        cout << "Item ID must be positive." << endl;
        return;
    }

    // Checks for duplicate item IDs
    for (int i = 0; i < lib.getItemXCount(); i++)
    {
        LibraryItem* existingItem = lib.getItem(i);

        if (existingItem &&
            existingItem->getItemId() == id)
        {
            cout << "Item ID already exists." << endl;
            return;
        }
    }

    string title;

    if (!MenuInput::text("Title: ", title))
        return;

    // Automatically manages memory before insertion
    unique_ptr<LibraryItem> item;

    // Adds a Book
    if (choice == 1)
    {
        string author;

        if (!MenuInput::text("Author: ", author))
            return;

        item = make_unique<Book>(id, title, author);
    }

    // Adds a Magazine
    else if (choice == 2)
    {
        int issue;

        if (!MenuInput::number("Issue number: ", issue))
            return;

        if (issue <= 0)
        {
            cout << "Issue number must be positive." << endl;
            return;
        }

        item = make_unique<Magazine>(id, title, issue);
    }

    // Adds an Ebook
    else if (choice == 3)
    {
        string author;
        string format;
        double size;

        if (!MenuInput::text("Author: ", author))
            return;

        if (!MenuInput::text("Format: ", format))
            return;

        if (!MenuInput::number("Size (MB): ", size))
            return;

        if (size <= 0)
        {
            cout << "File size must be positive." << endl;
            return;
        }

        item = make_unique<Ebook>(
            id, title, author, format, size
        );
    }

    else
    {
        return;
    }

    // Transfers ownership to Library after successful insertion
    lib.addItem(item.get());
    item.release();

    cout << "Item added successfully." << endl;
}

// Removes a library item
void Admin::removeItem(Library& lib)
{
    int id;

    if (!MenuInput::number("Item ID: ", id))
        return;

    if (id <= 0)
    {
        cout << "Item ID must be positive." << endl;
        return;
    }

    LibraryItem* item = lib.searchItem(id);

    if (!item)
        throw ItemNotFoundException();

    // Prevents removal of borrowed items
    if (!item->isAvailable())
    {
        cout << "Cannot remove a borrowed item." << endl;
        return;
    }

    lib.removeItem(id);

    cout << "Item removed successfully." << endl;
}

// Displays and manages the admin menu
void Admin::showMenu(Library& lib)
{
    while (true)
    {
        cout << "\n------ Admin Menu ------" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Add Magazine" << endl;
        cout << "3. Add Ebook" << endl;
        cout << "4. Remove Item" << endl;
        cout << "5. View All Items" << endl;
        cout << "6. Logout" << endl;
        cout << "------------------------" << endl;

        int choice;

        if (!MenuInput::number("Choice: ", choice))
        {
            if (!cin)
                return;

            continue;
        }

        try
        {
            switch (choice)
            {
                case 1:
                case 2:
                case 3:
                    addItem(lib, choice);
                    break;

                case 4:
                    removeItem(lib);
                    break;

                case 5:
                    if (lib.getItemXCount() == 0)
                    {
                        cout << "The library is empty." << endl;
                    }
                    else
                    {
                        lib.displayitems();
                    }
                    break;

                case 6:
                    cout << "Logged out successfully." << endl;
                    return;

                default:
                    cout << "Invalid choice." << endl;
            }
        }
        catch (const exception& e)
        {
            cout << "Operation failed: "
                 << e.what() << endl;
        }
    }
}

// Converts admin information into a saved string
string Admin::toFileString() const
{
    return "ADMIN|" +
           to_string(getUserId()) + "|" +
           getName() + "|" +
           getUsername() + "|" +
           getPasswordForSerialization() +
           "|0|0";
}