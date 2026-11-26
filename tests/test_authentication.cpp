#include "AuthenticationSystem.h"
#include "Admin.h"
#include "Member.h"
#include <cassert>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

int main()
{
    const auto file = std::filesystem::temp_directory_path() /
                      "library_borrowing_auth_test.txt";
    std::error_code ec;
    std::filesystem::remove(file, ec);

    AuthenticationSystem auth(file.string());

    // The first administrator can be created during initial setup.
    assert(auth.signup(1, "Initial Admin", "admin", "admin-pass", "ADMIN"));

    // Further administrator registrations are rejected.
    assert(!auth.signup(2, "Second Admin", "admin2", "pass", "ADMIN"));

    // Members can still register normally.
    assert(auth.signup(3, "Test Member", "member", "member-pass", "MEMBER"));

    // Duplicate IDs and usernames are rejected.
    assert(!auth.signup(1, "Duplicate ID", "another", "pass", "MEMBER"));
    assert(!auth.signup(4, "Duplicate Username", "member", "pass", "MEMBER"));

    std::unique_ptr<User> admin(auth.login("admin", "admin-pass"));
    assert(admin);
    assert(dynamic_cast<Admin*>(admin.get()) != nullptr);

    std::unique_ptr<User> member(auth.login("member", "member-pass"));
    assert(member);
    assert(dynamic_cast<Member*>(member.get()) != nullptr);

    assert(!auth.login("member", "wrong-password"));

    std::filesystem::remove(file, ec);
    std::cout << "All authentication tests passed!" << std::endl;
    return 0;
}
