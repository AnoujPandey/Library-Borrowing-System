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

    // Constructor restores saved member information
    Member(int id, string n, string user, string pass,
           int onTime, int overdue);

    // Records a book returned on time
    void recordOnTimeReturn();

    // Records a book returned late
    void recordOverdueReturn();

    // Checks whether the member qualifies as a Good Reader
    bool isGoodReader() const;

    // Returns the number of books returned on time
    int getOnTimeReturns() const;

    // Returns the number of overdue returns
    int getOverdueReturns() const;

    // Displays the member menu
    void showMenu(Library& lib) override;

    // Converts member information into a saved string
    string toFileString() const override;
};

#endif