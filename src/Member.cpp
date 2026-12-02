#include "Member.h"
#include "Library.h"
#include "MenuInput.h"
#include "ItemNotFoundException.h"
#include <iostream>
#include <stdexcept>
#include <exception>

using namespace std;

// Constructor creates a new member with zero return statistics
Member::Member(int id, const string& n,
               const string& user, const string& pass)
    : Member(id, n, user, pass, 0, 0)
{
}

// Constructor restores saved member information
Member::Member(int id, const string& n,
               const string& user, const string& pass,
               int onTime, int overdue)
    : User(id, n, user, pass),
      booksReturnedOnTime(onTime),
      overdueReturns(overdue)
{
    if (onTime < 0 || overdue < 0)
    {
        throw invalid_argument(
            "Return statistics cannot be negative."
        );
    }
}

// Records a book returned on time
void Member::recordOnTimeReturn()
{
    booksReturnedOnTime++;
}

// Records a book returned late
void Member::recordOverdueReturn()
{
    overdueReturns++;
}

// Checks whether the member qualifies as a Good Reader
bool Member::isGoodReader() const
{
    return booksReturnedOnTime >= 5 &&
           overdueReturns == 0;
}

// Returns the number of books returned on time
int Member::getOnTimeReturns() const
{
    return booksReturnedOnTime;
}

// Returns the number of overdue returns
int Member::getOverdueReturns() const
{
    return overdueReturns;
}

// Displays available library items grouped by category
void Member::viewAvailableItems(Library& lib) const
{
    lib.displayAvailableItems();
}

// Borrows a library item
void Member::borrowItem(Library& lib)
{
    // Check whether there is anything available to borrow
    bool found = false;

    for (int i = 0; i < lib.getItemXCount(); i++)
    {
        const LibraryItem* item = lib.getItem(i);

        if (item && item->isAvailable())
        {
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "No available items to borrow." << endl;
        return;
    }

    // Show the available inventory before asking for an item ID
    viewAvailableItems(lib);

    int id;

    if (!MenuInput::number("Enter item ID to borrow: ", id))
        return;

    if (id <= 0)
    {
        cout << "Item ID must be positive." << endl;
        return;
    }

    // Library manages borrowing and availability
    lib.borrowItem(id, getUserId());

    cout << "Item borrowed successfully." << endl;
}

// Returns a library item
void Member::returnItem(Library& lib)
{
    // Display only items currently borrowed by this member
    bool found = false;

    for (int i = 0; i < lib.getItemXCount(); i++)
    {
        const LibraryItem* item = lib.getItem(i);

        if (!item || item->isAvailable() ||
            item->getBorrowedBy() != getUserId())
            continue;

        if (!found)
        {
            cout << "\n========== Your Borrowed Items ==========" << endl;
            found = true;
        }

        item->displayInfo();
        cout << "------------------------------" << endl;
    }

    if (!found)
    {
        cout << "You have not borrowed any items yet." << endl;
        return;
    }

    int id;

    if (!MenuInput::number("Enter item ID to return: ", id))
        return;

    if (id <= 0)
    {
        cout << "Item ID must be positive." << endl;
        return;
    }

    LibraryItem* item = lib.searchItem(id);

    if (!item)
        throw ItemNotFoundException();

    // Checks whether this member borrowed the item
    if (item->isAvailable() ||
        item->getBorrowedBy() != getUserId())
    {
        cout << "You have not borrowed this item." << endl;
        return;
    }

    // Library handles returning and updating member statistics
    lib.returnItem(id);

    cout << "Item returned successfully." << endl;
}

// Displays member return statistics and Good Reader status
void Member::displayGoodReaderStatus() const
{
    cout << "\n------ Good Reader Status ------" << endl;

    cout << "On-time returns: "
         << getOnTimeReturns() << endl;

    cout << "Overdue returns: "
         << getOverdueReturns() << endl;

    cout << "Good Reader: "
         << (isGoodReader() ? "Yes" : "No")
         << endl;

    cout << "--------------------------------" << endl;
}

// Displays and manages the member menu
void Member::showMenu(Library& lib)
{
    while (true)
    {
        cout << "\n------ Member Menu ------" << endl;
        cout << "1. View Available Items" << endl;
        cout << "2. Borrow an Item" << endl;
        cout << "3. Return an Item" << endl;
        cout << "4. View Good Reader Status" << endl;
        cout << "5. Logout" << endl;
        cout << "-------------------------" << endl;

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
                    viewAvailableItems(lib);
                    break;

                case 2:
                    borrowItem(lib);
                    break;

                case 3:
                    returnItem(lib);
                    break;

                case 4:
                    displayGoodReaderStatus();
                    break;

                case 5:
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

// Converts member information into a saved string
string Member::toFileString() const
{
    return "MEMBER|" +
           to_string(getUserId()) + "|" +
           getName() + "|" +
           getUsername() + "|" +
           getPasswordForSerialization() + "|" +
           to_string(booksReturnedOnTime) + "|" +
           to_string(overdueReturns);
}