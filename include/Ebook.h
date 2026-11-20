#ifndef EBOOK_H
#define EBOOK_H

#include "LibraryItem.h"

class Ebook : public LibraryItem {
private:
    string author;
    string fileFormat;
    double fileSizeMB;

public:
    Ebook(int id, const string& title,
          const string& author,
          const string& format,
          double fileSizeMB);

    string getAuthor() const;
    string getFileFormat() const;
    double getFileSizeMB() const;

    void displayInfo() const override;
    string toFileString() const override;
};

#endif