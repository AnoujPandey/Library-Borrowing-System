#include "Library.h"
#include "Member.h"
#include "Book.h"
#include "Magazine.h"
#include "Ebook.h"
#include "ItemNotFoundException.h"
#include "ItemUnavailableException.h"
#include <chrono>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace
{
    constexpr int LOAN_DAYS = 14;

    // Counts UTC days since the Unix epoch
    int currentDay()
    {
        auto now = std::chrono::system_clock::now();

        auto hours = std::chrono::duration_cast<std::chrono::hours>(
            now.time_since_epoch()
        ).count();

        return static_cast<int>(hours / 24);
    }

    // Displays items belonging to a particular category
    template<class T>
    bool displayCategory(const Library& lib,
                         const char* heading,
                         bool availableOnly)
    {
        bool found = false;

        for (int i = 0; i < lib.getItemXCount(); i++)
        {
            const LibraryItem* item = lib.getItem(i);

            if (!item)
                continue;

            // Checks the actual item type
            if (!dynamic_cast<const T*>(item))
                continue;

            // Filters borrowed items when required
            if (availableOnly && !item->isAvailable())
                continue;

            // Displays category heading only once
            if (!found)
            {
                std::cout << "\n---------- "
                          << heading
                          << " ----------\n";

                found = true;
            }

            item->displayInfo();

            std::cout << "------------------------------\n";
        }

        return found;
    }
}

// Initializes the library
Library::Library()
    : items{}, users{}, itemCount(0), userCount(0)
{
}

// Releases all dynamically allocated items and users
Library::~Library()
{
    for (int i = 0; i < itemCount; i++)
        delete items[i];

    for (int i = 0; i < userCount; i++)
        delete users[i];
}

// Adds an item to the library
void Library::addItem(LibraryItem* item)
{
    if (!item || item->getItemId() <= 0)
        throw std::invalid_argument("Invalid library item.");

    if (searchItem(item->getItemId()))
        throw LibraryException("Item ID already exists.");

    if (itemCount >= CAPACITY)
        throw LibraryFullException();

    items[itemCount++] = item;
}

// Searches for an item by its ID
LibraryItem* Library::searchItem(int id)
{
    for (int i = 0; i < itemCount; i++)
    {
        if (items[i]->getItemId() == id)
            return items[i];
    }

    return nullptr;
}

// Removes an available item from the library
void Library::removeItem(int id)
{
    for (int i = 0; i < itemCount; i++)
    {
        if (items[i]->getItemId() != id)
            continue;

        if (!items[i]->isAvailable())
            throw LibraryException(
                "Cannot remove a borrowed item."
            );

        delete items[i];

        // Shifts remaining items to fill the empty position
        for (int j = i; j < itemCount - 1; j++)
            items[j] = items[j + 1];

        items[--itemCount] = nullptr;

        return;
    }

    throw ItemNotFoundException();
}

// Displays library items grouped by category
void Library::displayGroupedItems(bool availableOnly) const
{
    bool books = displayCategory<Book>(
        *this, "BOOKS", availableOnly
    );

    bool magazines = displayCategory<Magazine>(
        *this, "MAGAZINES", availableOnly
    );

    bool ebooks = displayCategory<Ebook>(
        *this, "EBOOKS", availableOnly
    );

    // Displays a message when no matching items exist
    if (!books && !magazines && !ebooks)
    {
        if (availableOnly)
            std::cout << "No available items found.\n";
        else
            std::cout << "The library is empty.\n";
    }
}

// Displays all library items for Admin
void Library::displayitems() const
{
    std::cout << "\n========== All Library Items ==========\n";

    displayGroupedItems(false);
}

// Displays available library items for Member
void Library::displayAvailableItems() const
{
    std::cout << "\n========== Available Items ==========\n";

    displayGroupedItems(true);
}

// Adds a user to the library
void Library::addUser(User* user)
{
    if (!user || user->getUserId() <= 0)
        throw std::invalid_argument("Invalid user.");

    // Prevents duplicate user IDs and usernames
    for (int i = 0; i < userCount; i++)
    {
        if (users[i]->getUserId() == user->getUserId() ||
            users[i]->getUsername() == user->getUsername())
        {
            throw LibraryException(
                "User ID or username already exists."
            );
        }
    }

    if (userCount >= CAPACITY)
        throw LibraryFullException();

    users[userCount++] = user;
}

// Searches for a user by ID
User* Library::findUser(int id)
{
    for (int i = 0; i < userCount; i++)
    {
        if (users[i]->getUserId() == id)
            return users[i];
    }

    return nullptr;
}

// Allows a registered member to borrow an item
void Library::borrowItem(int itemId, int userId)
{
    Member* member = dynamic_cast<Member*>(
        findUser(userId)
    );

    if (!member)
    {
        throw LibraryException(
            "Only registered members can borrow items."
        );
    }

    LibraryItem* item = searchItem(itemId);

    if (!item)
        throw ItemNotFoundException();

    // Assigns a due date 14 days from the current day
    item->borrow(userId, currentDay() + LOAN_DAYS);
}

// Returns an item and updates the member's statistics
void Library::returnItem(int itemId)
{
    LibraryItem* item = searchItem(itemId);

    if (!item)
        throw ItemNotFoundException();

    if (item->isAvailable())
    {
        throw LibraryException(
            "Item has not been borrowed."
        );
    }

    // Finds the member who borrowed the item
    Member* member = dynamic_cast<Member*>(
        findUser(item->getBorrowedBy())
    );

    if (!member)
        throw LibraryException("Borrowing member not found.");

    // Checks whether the item was returned on time
    bool onTime = currentDay() <= item->getDueDay();

    int count = onTime ? member->getOnTimeReturns()
                       : member->getOverdueReturns();

    // Prevents integer overflow
    if (count == std::numeric_limits<int>::max())
        throw LibraryException("Return counter limit reached.");

    // Resets the item's borrowing state
    item->returnItem();

    // Updates the member's return statistics
    if (onTime)
        member->recordOnTimeReturn();
    else
        member->recordOverdueReturn();
}
