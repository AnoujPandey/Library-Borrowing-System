#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

// Admin class stores information and functions for library administrators
class Admin : public User
{
public:
    // Constructor stores admin information
    Admin(int id, string n, string user, string pass);

    // Displays the admin menu
    void showMenu(Library& lib) override;

    // Converts admin information into a saved string
    string toFileString() const override;
};

#endif