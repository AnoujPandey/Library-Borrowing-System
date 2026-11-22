#include "Admin.h"
#include <iostream>

// Constructor stores admin information
Admin::Admin(int id, string n, string user, string pass)
    : User(id, n, user, pass)
{
}

// Displays the admin menu
void Admin::showMenu(Library& lib)
{
    cout << "\n------ Admin Menu ------" << endl;
    cout << "1. Add Book" << endl;
    cout << "2. Add Magazine" << endl;
    cout << "3. Remove Item" << endl;
    cout << "4. View All Items" << endl;
    cout << "5. Logout" << endl;
    cout << "------------------------" << endl;
}

// Converts admin information into a saved string
string Admin::toFileString() const
{
    return "ADMIN|" + to_string(userId) + "|" + name + "|" +
           getUsername() + "|" + getPasswordForSerialization() +
           "|0|0";
}