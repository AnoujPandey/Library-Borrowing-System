#include "Ebook.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <limits>

Ebook::Ebook(int id, const string& title,
             const string& author,
             const string& format,
             double fileSizeMB)
    : LibraryItem(id, title),
      author(author),
      fileFormat(format),
      fileSizeMB(fileSizeMB)
{
}

string Ebook::getAuthor() const {
    return author;
}

string Ebook::getFileFormat() const {
    return fileFormat;
}

double Ebook::getFileSizeMB() const {
    return fileSizeMB;
}

void Ebook::displayInfo() const {
    cout << "Ebook ID: " << getItemId() << endl;
    cout << "Title: " << getTitle() << endl;
    cout << "Author: " << author << endl;
    cout << "Format: " << fileFormat << endl;
    cout << "File Size: " << fileSizeMB << " MB" << endl;
    cout << "Available: "
         << (isAvailable() ? "Yes" : "No") << endl;
}

string Ebook::toFileString() const
{
    ostringstream size;

    size << setprecision(numeric_limits<double>::max_digits10)
         << fileSizeMB;

    return "EBOOK|" +
           to_string(getItemId()) + "|" +
           getTitle() + "|" +
           to_string(isAvailable()) + "|" +
           to_string(getBorrowedBy()) + "|" +
           to_string(getDueDay()) + "|" +
           author + "|" +
           fileFormat + "|" +
           size.str();
}