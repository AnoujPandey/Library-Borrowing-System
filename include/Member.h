#ifndef MEMBER_H
#define MEMBER_H

#include "User.h"

// Member class manages library member information
class Member : public User
{
private:
    int booksReturnedOnTime;
    int overdueReturns;

    // Member menu operations
    void viewAvailableItems(Library& lib) const;
    void borrowItem(Library& lib);
    void returnItem(Library& lib);
    void displayGoodReaderStatus() const;

public:
    // Constructor creates a new member
    Member(int id, const std::string& n,
           const std::string& user,
           const std::string& pass);

    // Constructor restores saved member information
    Member(int id, const std::string& n,
           const std::string& user,
           const std::string& pass,
           int onTime, int overdue);

    // Records a book returned on time
    void recordOnTimeReturn();

    // Records a book returned late
    void recordOverdueReturn();

    // Checks Good Reader status
    bool isGoodReader() const;

    // Returns member statistics
    int getOnTimeReturns() const;
    int getOverdueReturns() const;

    // Displays the member menu
    void showMenu(Library& lib) override;

    // Converts member information into a saved string
    std::string toFileString() const override;
};

#endif