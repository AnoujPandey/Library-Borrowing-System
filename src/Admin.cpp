#include "Admin.h"
#include "Library.h"
#include "MenuInput.h"
#include "ItemNotFoundException.h"
#include "Book.h"
#include "Magazine.h"
#include "Ebook.h"
#include <iostream>
#include <memory>

// Constructor stores admin information
Admin::Admin(int id, string n, string user, string pass)
    : User(id, n, user, pass)
{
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

        int choice, id, issue;
        string title, author, format;
        double size;

        if (!MenuInput::number("Choice: ", choice))
        {
            if (!cin)
                return;

            continue;
        }

        try
        {
            // Logout
            if (choice == 6)
            {
                return;
            }

            // Displays all library items
            if (choice == 5)
            {
                lib.displayitems();
                continue;
            }

            // Validates menu choice
            if (choice < 1 || choice > 4)
            {
                cout << "Invalid choice." << endl;
                continue;
            }

            if (!MenuInput::number("Item ID: ", id)
                || id <= 0)
            {
                continue;
            }

            // Removes a library item
            if (choice == 4)
            {
                LibraryItem* item = lib.searchItem(id);

                if (!item)
                {
                    throw ItemNotFoundException();
                }

                if (!item->isAvailable())
                {
                    cout << "Cannot remove a borrowed item."
                         << endl;

                    continue;
                }

                lib.removeItem(id);
                continue;
            }

            // Checks for duplicate item IDs
            bool duplicate = false;

            for (int i = 0; i < lib.getItemXCount(); i++)
            {
                LibraryItem* item = lib.getItem(i);

                if (item && item->getItemId() == id)
                {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate)
            {
                cout << "Item ID already exists." << endl;
                continue;
            }

            if (!MenuInput::text("Title: ", title))
            {
                continue;
            }

            // Automatically manages memory before insertion
            unique_ptr<LibraryItem> item;

            // Adds a Book
            if (choice == 1)
            {
                if (!MenuInput::text("Author: ", author))
                {
                    continue;
                }

                item.reset(new Book(id, title, author));
            }

            // Adds a Magazine
            else if (choice == 2)
            {
                if (!MenuInput::number("Issue number: ", issue)
                    || issue <= 0)
                {
                    continue;
                }

                item.reset(new Magazine(id, title, issue));
            }

            // Adds an Ebook
            else if (choice == 3)
            {
                if (!MenuInput::text("Author: ", author) ||
                    !MenuInput::text("Format: ", format) ||
                    !MenuInput::number("Size (MB): ", size) ||
                    size <= 0)
                {
                    continue;
                }

                item.reset(new Ebook(
                    id, title, author, format, size
                ));
            }

            // Transfers ownership to Library after successful insertion
            lib.addItem(item.get());
            item.release();
        }
        catch (const exception& e)
        {
            cout << e.what() << endl;
        }
    }
}

// Converts admin information into a saved string
string Admin::toFileString() const
{
    return "ADMIN|" + to_string(userId) + "|" + name + "|" +
           getUsername() + "|" + getPasswordForSerialization() +
           "|0|0";
}