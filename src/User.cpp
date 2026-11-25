#include "User.h"
#include <stdexcept>

using namespace std;

// Constructor initializes and validates user information
User::User(int id, const string& n,
           const string& user, const string& pass)
    : userId(id), name(n), username(user), password(pass)
{
    if (id <= 0)
        throw invalid_argument("User ID must be positive.");

    if (n.find_first_not_of(" \t") == string::npos ||
        n.find_first_of("|\r\n") != string::npos)
        throw invalid_argument("Invalid user name.");

    if (user.find_first_not_of(" \t") == string::npos ||
        user.find_first_of("|\r\n") != string::npos)
        throw invalid_argument("Invalid username.");

    if (pass.find_first_not_of(" \t") == string::npos ||
        pass.find_first_of("|\r\n") != string::npos)
        throw invalid_argument("Invalid password.");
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
bool User::checkPassword(const string& enteredPassword) const
{
    return password == enteredPassword;
}

// Returns the password for saving user information
string User::getPasswordForSerialization() const
{
    return password;
}

// Virtual destructor
User::~User() = default;