#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "LibraryItem.h"
#include <string>

class Magazine : public LibraryItem {
private:
    int issueNumber;

public:
    Magazine(int id, std::string title, int issue);

    void displayInfo() const override;
    std::string toFileString() const override;

    int getIssueNumber() const;
};

#endif
