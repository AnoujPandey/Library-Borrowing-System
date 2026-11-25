#ifndef USER_H
#define USER_H

#include <string>

class Library;

// Abstract base class for all library users
class User
{
private:
    int userId;
    std::string name;
    std::string username;
    std::string password;

protected:
    // Allows derived classes to serialize credentials
    std::string getPasswordForSerialization() const;

public:
    // Constructor
    User(int id, const std::string& n,
         const std::string& user,
         const std::string& pass);

    // Getters
    int getUserId() const;
    std::string getName() const;
    std::string getUsername() const;

    // Checks whether the entered password matches
    bool checkPassword(const std::string& enteredPassword) const;

    // Displays the menu for the specific user type
    virtual void showMenu(Library& lib) = 0;

    // Converts user information into a saved string
    virtual std::string toFileString() const = 0;

    // Virtual destructor
    virtual ~User();
};

#endif