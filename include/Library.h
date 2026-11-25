#ifndef LIBRARY_H
#define LIBRARY_H

#include "LibraryItem.h"
#include "User.h"
#include "LibraryException.h"

class Library
{
private:
    static constexpr int CAPACITY = 100;

    LibraryItem* items[CAPACITY];
    User* users[CAPACITY];

    int itemCount;
    int userCount;
    // Displays items grouped by category
    void displayGroupedItems(bool availableOnly) const;

public:
    Library();
    ~Library();

    // Prevents copying of owned pointers
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    // Item management
    // Ownership transfers only after successful insertion
    void addItem(LibraryItem* item);
    void removeItem(int id);
    LibraryItem* searchItem(int id);
    void displayitems() const;
    void displayAvailableItems() const;

    // Borrowing and returning
    void borrowItem(int itemId, int userId);
    void returnItem(int itemId);

    // User management
    // Ownership transfers only after successful insertion
    void addUser(User* user);
    User* findUser(int id);

    // Getters for menus and FileManager
    int getItemXCount() const
    {
        return itemCount;
    }

    LibraryItem* getItem(int index) const
    {
        if (index < 0 || index >= itemCount)
            return nullptr;

        return items[index];
    }

    int getUserCount() const
    {
        return userCount;
    }

    User* getUserAt(int index) const
    {
        if (index < 0 || index >= userCount)
            return nullptr;

        return users[index];
    }
};

#endif