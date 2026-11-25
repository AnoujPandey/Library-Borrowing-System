#ifndef LIBRARYITEM_H
#define LIBRARYITEM_H

#include <string>

using namespace std;

// Abstract base class for all library items
class LibraryItem
{
private:
    int itemId;
    string title;
    bool available;
    int borrowedBy;
    int dueDay;

public:
    // Constructor
    LibraryItem(int id, const string& itemTitle,
                bool isAvailable = true,
                int borrower = -1,
                int due = -1);

    // Getters
    int getItemId() const;
    string getTitle() const;
    bool isAvailable() const;
    int getBorrowedBy() const;
    int getDueDay() const;

    // Manages borrowing and returning
    void borrow(int userId, int due);
    void returnItem();

    // Virtual destructor
    virtual ~LibraryItem() = default;

    // Displays item information
    virtual void displayInfo() const = 0;

    // Converts item information into a saved string
    virtual string toFileString() const = 0;
};

#endif