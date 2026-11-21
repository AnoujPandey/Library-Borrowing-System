#include <cassert>
#include <iostream>
#include <string>
#include "User.h"

using namespace std;

// Simple child class for testing the abstract User class
class TestUser : public User
{
public:
    TestUser(int id, string name, string username, string password)
        : User(id, name, username, password)
    {
    }

    void showMenu(Library& lib) override
    {
    }

    string toFileString() const override
    {
        return "";
    }
};

int main()
{
    TestUser user(101, "Anouj", "anouj123", "password123");

    // Test constructor and getters
    assert(user.getUserId() == 101);
    assert(user.getName() == "Anouj");
    assert(user.getUsername() == "anouj123");

    // Test password checking
    assert(user.checkPassword("password123") == true);
    assert(user.checkPassword("wrongpassword") == false);

    cout << "All User class tests passed!" << endl;

    return 0;
}