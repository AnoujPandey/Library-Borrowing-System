#include "Admin.h"
#include <iostream>
#include <cassert>

using namespace std;

int main()
{
    Admin admin(201, "Admin", "admin", "pass");

    // Test 1: Constructor and getters
    assert(admin.getUserId() == 201);
    assert(admin.getName() == "Admin");
    assert(admin.getUsername() == "admin");

    // Test 2: Password verification
    assert(admin.checkPassword("pass"));
    assert(!admin.checkPassword("wrong"));

    // Test 3: Admin serialization
    assert(admin.toFileString() ==
           "ADMIN|201|Admin|admin|pass|0|0");

    cout << "All Admin class tests passed!" << endl;

    return 0;
}