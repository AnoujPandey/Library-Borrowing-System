#ifdef NDEBUG
#undef NDEBUG
#endif

#include "User.h"
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <memory>

using namespace std;

// Concrete child class for testing the abstract User class
class TestUser : public User
{
private:
    bool& destroyed;

public:
    TestUser(int id, const string& fullName,
             const string& user, const string& pass,
             bool& flag)
        : User(id, fullName, user, pass),
          destroyed(flag)
    {
    }

    void showMenu(Library&) override
    {
    }

    string toFileString() const override
    {
        return "";
    }

    ~TestUser() override
    {
        destroyed = true;
    }
};

// Verifies that invalid user information is rejected
void expectInvalid(int id, string name,
                   string user, string pass)
{
    bool destroyed = false;
    bool caught = false;

    try
    {
        TestUser invalid(id, name, user, pass, destroyed);
    }
    catch (const invalid_argument&)
    {
        caught = true;
    }

    assert(caught);
}

int main()
{
    // Test abstract class and virtual destructor
    static_assert(is_abstract<User>::value);
    static_assert(has_virtual_destructor<User>::value);

    bool destroyed = false;

    {
        unique_ptr<User> user = make_unique<TestUser>(
            101, "Test User", "test123", "pass123",
            destroyed
        );

        // Test constructor and getters
        assert(user->getUserId() == 101);
        assert(user->getName() == "Test User");
        assert(user->getUsername() == "test123");

        // Test password checking
        assert(user->checkPassword("pass123"));
        assert(!user->checkPassword("wrong"));

        assert(!destroyed);
    }

    // Test polymorphic destruction
    assert(destroyed);

    // Test invalid user information
    expectInvalid(0, "Test", "user", "pass");
    expectInvalid(-1, "Test", "user", "pass");
    expectInvalid(1, "", "user", "pass");
    expectInvalid(1, "Test", " \t", "pass");
    expectInvalid(1, "Test", "user", "");
    expectInvalid(1, "Test|Name", "user", "pass");
    expectInvalid(1, "Test", "bad\nuser", "pass");
    expectInvalid(1, "Test", "user", "bad\rpass");

    cout << "All User class tests passed!" << endl;

    return 0;
}