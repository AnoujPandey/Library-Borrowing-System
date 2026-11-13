#include "Book.h"
#include <iostream>


Book::Book(int id, const string& title, const string& author)
    : LibraryItem(id, title),
      author(author)
{
}
void Book::displayInfo() const {
    cout << "Book ID: " << getItemId() << endl;
    cout << "Title: " << getTitle() << endl;
    cout << "Author: " << author << endl;

    cout << "Available: "
         << (isAvailable() ? "Yes" : "No") << endl;
}