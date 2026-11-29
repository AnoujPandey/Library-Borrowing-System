#include "Book.h"
#include <iostream>
#include <stdexcept>

using namespace std;

Book::Book(int id, const string& title, const string& author)
    : LibraryItem(id, title),
      author(author)
{
    if (author.find_first_not_of(" \t") == string::npos ||
        author.find_first_of("|\r\n") != string::npos)
        throw invalid_argument("Invalid book author.");
}

string Book::getAuthor() const
{
    return author;
}

void Book::displayInfo() const
{
    cout << "Book ID: " << getItemId() << endl;
    cout << "Title: " << getTitle() << endl;
    cout << "Author: " << author << endl;
    cout << "Available: "
         << (isAvailable() ? "Yes" : "No") << endl;
}

string Book::toFileString() const
{
    return "BOOK|" +
           to_string(getItemId()) + "|" +
           getTitle() + "|" +
           to_string(isAvailable()) + "|" +
           to_string(getBorrowedBy()) + "|" +
           to_string(getDueDay()) + "|" +
           author;
}
