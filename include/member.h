#ifndef MEMBER_H
#define MEMBER_H

#include "User.h"

// Member class stores information about library members
class Member : public User
{
private:
    int booksReturnedOnTime;
    int overdueReturns;

public:
    // Constructor stores member information
    Member(int id, string n, string user, string pass);

    // Records a book returned on time
    void recordOnTimeReturn();

    // Records a book returned late
    void recordOverdueReturn();

    // Checks whether the member qualifies as a Good Reader
    bool isGoodReader() const;

    // Displays the member menu
    void showMenu(Library& lib) override;

    // Converts member information into a saved string
    string toFileString() const override;
};

#endif