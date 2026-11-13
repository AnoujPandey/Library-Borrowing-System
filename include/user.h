#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
using namespace std;

class Library;

// User class stores common information for all library users
class User
{
protected:
    int userId;
    string name;

private:
    string username;
    string password;

public:
    // Constructor stores user information
    User(int id, string n, string user, string pass);

    // Returns the user ID
    int getUserId() const;

    // Returns the user's name
    string getName() const;

    // Returns the username
    string getUsername() const;

    // Checks whether the entered password matches the saved password
    bool checkPassword(string enteredPassword) const;

    // Displays the menu for the specific user type
    virtual void showMenu(Library& lib) = 0;

    // Converts user information into a saved string
    virtual string toFileString() const = 0;

    // Allows proper cleanup of child class objects
    virtual ~User();
};

#endif