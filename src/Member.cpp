#include "Member.h"
#include "Library.h"
#include "MenuInput.h"
#include "ItemNotFoundException.h"
#include <iostream>

// Constructor stores member information
Member::Member(int id, string n, string user, string pass)
    : User(id, n, user, pass)
{
    booksReturnedOnTime = 0;
    overdueReturns = 0;
}

// Constructor restores saved member information
Member::Member(int id, string n, string user, string pass,
               int onTime, int overdue)
    : User(id, n, user, pass)
{
    booksReturnedOnTime = onTime;
    overdueReturns = overdue;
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
    return booksReturnedOnTime >= 5 && overdueReturns == 0;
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

        int choice, id;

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
                {
                    for (int i = 0; i < lib.getItemXCount(); i++)
                    {
                        LibraryItem* item = lib.getItem(i);

                        if (item && item->isAvailable())
                        {
                            item->displayInfo();
                        }
                    }

                    break;
                }

                case 2:
                {
                    if (MenuInput::number("Item ID: ", id)
                        && id > 0)
                    {
                        lib.borrowItem(id, getUserId());
                    }

                    break;
                }

                case 3:
                {
                    if (!MenuInput::number("Item ID: ", id)
                        || id <= 0)
                    {
                        break;
                    }

                    LibraryItem* item = lib.searchItem(id);

                    if (!item)
                    {
                        throw ItemNotFoundException();
                    }

                    if (item->isAvailable() ||
                        item->getBorrowedBy() != getUserId())
                    {
                        cout << "You have not borrowed this item."
                             << endl;

                        break;
                    }

                    // Library updates the member's return statistics
                    lib.returnItem(id);

                    break;
                }

                case 4:
                {
                    cout << "\nOn-time returns: "
                         << getOnTimeReturns() << endl;

                    cout << "Overdue returns: "
                         << getOverdueReturns() << endl;

                    cout << "Good Reader: "
                         << (isGoodReader() ? "Yes" : "No")
                         << endl;

                    break;
                }

                case 5:
                    return;

                default:
                    cout << "Invalid choice." << endl;
            }
        }
        catch (const exception& e)
        {
            cout << e.what() << endl;
        }
    }
}

// Converts member information into a saved string
string Member::toFileString() const
{
    return "MEMBER|" + to_string(userId) + "|" + name + "|" +
           getUsername() + "|" + getPasswordForSerialization() +
           "|" + to_string(booksReturnedOnTime) + "|" +
           to_string(overdueReturns);
}