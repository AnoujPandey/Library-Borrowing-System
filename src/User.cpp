#include "User.h"

// Constructor
User::User(int id, string n, string user, string pass)
{
    userId = id;
    name = n;
    username = user;
    password = pass;
}

// Returns the user ID
int User::getUserId() const
{
    return userId;
}

// Returns the user's name
string User::getName() const
{
    return name;
}

// Returns the username
string User::getUsername() const
{
    return username;
}

// Checks whether the entered password matches
bool User::checkPassword(string enteredPassword) const
{
    return password == enteredPassword;
}
// Returns the password for saving user information
string User::getPasswordForSerialization() const
{
    return password;
}

// Virtual destructor
User::~User()
{
}