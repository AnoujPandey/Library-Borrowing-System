#include "User.h"

// Constructor stores user information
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

// Checks whether the entered password matches the saved password
bool User::checkPassword(string enteredPassword) const
{
    return password == enteredPassword;
}

// Allows proper cleanup of child class objects
User::~User()
{
}