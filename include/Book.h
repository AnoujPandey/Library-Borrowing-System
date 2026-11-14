#ifndef BOOK_H
#define BOOK_H

#include "LibraryItem.h"

class Book : public LibraryItem {
private:
    string author;

public:
    Book(int id, const string& title, const string& author);

    string getAuthor() const;

    void displayInfo() const override;
    string toFileString() const override;
};

#endif