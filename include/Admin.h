#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

// Admin class manages library administration
class Admin : public User
{
private:
    // Adds a Book, Magazine or Ebook
    void addItem(Library& lib, int choice);

    // Removes a library item
    void removeItem(Library& lib);

public:
    // Constructor
    Admin(int id, const std::string& n,
          const std::string& user,
          const std::string& pass);

    // Displays the admin menu
    void showMenu(Library& lib) override;

    // Converts admin information into a saved string
    std::string toFileString() const override;
};

#endif