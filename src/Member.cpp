#include "Member.h"
#include <iostream>

// Constructor stores member information
Member::Member(int id, string n, string user, string pass)
    : User(id, n, user, pass)
{
    booksReturnedOnTime = 0;
    overdueReturns = 0;
}

// Constructor restores saved member information
Member::Member(int id, string n, string user, string pass,
               int onTime, int overdue)
    : User(id, n, user, pass)
{
    booksReturnedOnTime = onTime;
    overdueReturns = overdue;
}

// Records a book returned on time
void Member::recordOnTimeReturn()
{
    booksReturnedOnTime++;
}

// Records a book returned late
void Member::recordOverdueReturn()
{
    overdueReturns++;
}

// Checks whether the member qualifies as a Good Reader
bool Member::isGoodReader() const
{
    return booksReturnedOnTime >= 5 && overdueReturns == 0;
}

// Returns the number of books returned on time
int Member::getOnTimeReturns() const
{
    return booksReturnedOnTime;
}

// Returns the number of overdue returns
int Member::getOverdueReturns() const
{
    return overdueReturns;
}

// Displays the member menu
void Member::showMenu(Library& lib)
{
    cout << "\n------ Member Menu ------" << endl;
    cout << "1. View Available Items" << endl;
    cout << "2. Borrow an Item" << endl;
    cout << "3. Return an Item" << endl;
    cout << "4. View Good Reader Status" << endl;
    cout << "5. Logout" << endl;
    cout << "-------------------------" << endl;
}

// Converts member information into a saved string
string Member::toFileString() const
{
    return "MEMBER|" + to_string(userId) + "|" + name + "|" +
           getUsername() + "|" + getPasswordForSerialization() + "|" +
           to_string(booksReturnedOnTime) + "|" +
           to_string(overdueReturns);
}