#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
using namespace std;

class Library;

// Abstract base class for all library users
class User
{
protected:
    int userId;
    string name;
    string getPasswordForSerialization() const;

private:
    string username;
    string password;

public:
    // Constructor
    User(int id, string n, string user, string pass);

    // Getters
    int getUserId() const;
    string getName() const;
    string getUsername() const;

    // Checks the entered password
    bool checkPassword(string enteredPassword) const;

    // Displays the menu for the specific user type
    virtual void showMenu(Library& lib) = 0;

    // Converts user information into a saved string
    virtual string toFileString() const = 0;

    // Virtual destructor
    virtual ~User();
};

#endif