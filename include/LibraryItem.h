#ifndef LIBRARYITEM_H
#define LIBRARYITEM_H

#include <string>

using namespace std;

class LibraryItem {
private:
    int itemId;
    string title;
    bool available;
    int borrowedBy;
    int dueDay;
public:
    LibraryItem(int id, const string& itemTitle,
                bool isAvailable = true,
                int borrower = -1,
                int due = -1);
    int getItemId() const;
    string getTitle() const;
    bool isAvailable() const;
    int getBorrowedBy() const;
    int getDueDay() const;

    void setAvailable(bool status);

    virtual ~LibraryItem() = default;

    virtual void displayInfo() const = 0;

    virtual string toFileString() const = 0;
};

#endif