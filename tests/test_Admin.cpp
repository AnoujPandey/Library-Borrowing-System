#ifdef NDEBUG
#undef NDEBUG
#endif

#include "Admin.h"
#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <type_traits>

using namespace std;

int main()
{
    // Test inheritance
    static_assert(is_base_of<User, Admin>::value);

    // Test polymorphic object creation
    unique_ptr<User> user = make_unique<Admin>(
        201, "Admin", "admin", "pass"
    );

    // Test constructor and getters
    assert(user->getUserId() == 201);
    assert(user->getName() == "Admin");
    assert(user->getUsername() == "admin");

    // Test password checking
    assert(user->checkPassword("pass"));
    assert(!user->checkPassword("wrong"));

    // Test runtime object type
    assert(dynamic_cast<Admin*>(user.get()) != nullptr);

    // Test polymorphic serialization
    assert(user->toFileString() ==
           "ADMIN|201|Admin|admin|pass|0|0");

    // Test invalid Admin construction
    bool caught = false;

    try
    {
        Admin invalid(0, "Admin", "admin", "pass");
    }
    catch (const invalid_argument&)
    {
        caught = true;
    }

    assert(caught);

    cout << "All Admin class tests passed!" << endl;

    return 0;
}