#include "AuthenticationSystem.h"
#include "Member.h"
#include "Admin.h"
#include <iostream>
#include <cassert>
#include <filesystem>
#include <memory>

using namespace std;

int main()
{
    // Creates a temporary test directory
    auto dir = filesystem::temp_directory_path()
               / "lbs-auth-test";

    if (!filesystem::create_directory(dir))
    {
        cout << "Cannot create test directory." << endl;
        return 1;
    }

    auto path = dir / "users.txt";

    AuthenticationSystem auth(path.string());

    // Test 1: Member signup
    assert(auth.signup(
        1, "Member", "member", "pass", "MEMBER"
    ));

    // Test 2: Admin signup
    assert(auth.signup(
        2, "Admin", "admin", "pass", "ADMIN"
    ));

    // Test 3: Duplicate ID prevention
    assert(!auth.signup(
        1, "Other", "other", "pass", "MEMBER"
    ));

    // Test 4: Duplicate username prevention
    assert(!auth.signup(
        3, "Other", "member", "pass", "MEMBER"
    ));

    // Test 5: Invalid field validation
    assert(!auth.signup(
        3, "Other", "bad|name", "pass", "MEMBER"
    ));

    // Test 6: Invalid role validation
    assert(!auth.signup(
        3, "Other", "other", "pass", "UNKNOWN"
    ));

    // Test 7: Incorrect password
    assert(auth.login("member", "wrong") == nullptr);

    // Test 8: Successful Member login
    unique_ptr<User> user(
        auth.login("member", "pass")
    );

    assert(dynamic_cast<Member*>(user.get()) != nullptr);

    // Test 9: Successful Admin login
    unique_ptr<User> admin(
        auth.login("admin", "pass")
    );

    assert(dynamic_cast<Admin*>(admin.get()) != nullptr);

    // Test 10: Update member statistics
    assert(auth.updateMemberStats(1, 5, 0));

    // Test 11: Prevent updating Admin statistics
    assert(!auth.updateMemberStats(2, 5, 0));

    // Test 12: Restore saved member statistics
    AuthenticationSystem reopened(path.string());

    user.reset(reopened.login("member", "pass"));

    Member* member = dynamic_cast<Member*>(user.get());

    assert(member != nullptr);
    assert(member->isGoodReader());
    assert(member->getOnTimeReturns() == 5);
    assert(member->getOverdueReturns() == 0);

    // Removes temporary test files
    filesystem::remove(path);
    filesystem::remove(dir);

    cout << "All AuthenticationSystem tests passed!" << endl;

    return 0;
}