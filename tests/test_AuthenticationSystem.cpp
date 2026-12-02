#ifdef NDEBUG
#undef NDEBUG
#endif

#include "AuthenticationSystem.h"
#include "Member.h"
#include "Admin.h"
#include <cassert>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <memory>
#include <chrono>
#include <iterator>
#include <stdexcept>

using namespace std;

namespace fs = filesystem;

// Creates a unique temporary directory and cleans it up
class TestDirectory
{
public:
    fs::path path;

    TestDirectory()
    {
        auto stamp = chrono::steady_clock::now()
                         .time_since_epoch().count();

        for (int i = 0; i < 100; i++)
        {
            path = fs::temp_directory_path() /
                   ("lbs-auth-" + to_string(stamp) +
                    "-" + to_string(i));

            if (fs::create_directory(path))
                return;
        }

        throw runtime_error(
            "Cannot create test directory."
        );
    }

    ~TestDirectory()
    {
        error_code ec;
        fs::remove_all(path, ec);
    }
};

// Writes test data into a file
void writeFile(const fs::path& path,
               const string& content)
{
    ofstream file(path, ios::binary);

    file << content;
    file.close();

    assert(!file.fail());
}

// Reads the complete contents of a file
string readFile(const fs::path& path)
{
    ifstream file(path, ios::binary);

    assert(file.is_open());

    return string(
        istreambuf_iterator<char>(file),
        istreambuf_iterator<char>()
    );
}

int main()
{
    TestDirectory dir;

    auto path = dir.path / "users.txt";

    AuthenticationSystem auth(path.string());

    // Test 1: Missing account file
    assert(auth.login("member", "pass") == nullptr);
    assert(!auth.hasAdmin());

    writeFile(path, "");
    assert(!auth.hasAdmin());

    // Test 2: Member and Admin signup
    assert(auth.signup(
        1, "Member", "member", "pass", "MEMBER"
    ));
    assert(!auth.hasAdmin());

    assert(auth.signup(
        2, "Admin", "admin", "pass", "ADMIN"
    ));
    assert(auth.hasAdmin());
    assert(!auth.signup(3, "Second Admin", "admin2", "pass", "ADMIN"));

    // Test 3: Duplicate ID prevention
    assert(!auth.signup(
        1, "Other", "other", "pass", "MEMBER"
    ));

    // Test 4: Duplicate username prevention
    assert(!auth.signup(
        3, "Other", "member", "pass", "MEMBER"
    ));

    // Test 5: Invalid user ID
    assert(!auth.signup(
        0, "Other", "other", "pass", "MEMBER"
    ));

    // Test 6: Invalid role
    assert(!auth.signup(
        3, "Other", "other", "pass", "UNKNOWN"
    ));

    // Test 7: Invalid account fields
    assert(!auth.signup(
        3, "Other", "bad|name", "pass", "MEMBER"
    ));

    assert(!auth.signup(
        3, " \t", "other", "pass", "MEMBER"
    ));

    assert(!auth.signup(
        3, "Other", "other", "", "MEMBER"
    ));

    // Test 8: Incorrect password
    assert(auth.login("member", "wrong") == nullptr);

    // Test 9: Successful Member and Admin login
    unique_ptr<User> user(
        auth.login("member", "pass")
    );

    unique_ptr<User> admin(
        auth.login("admin", "pass")
    );

    assert(dynamic_cast<Member*>(user.get()) != nullptr);
    assert(dynamic_cast<Admin*>(admin.get()) != nullptr);

    // Test 10: Update member statistics
    assert(auth.updateMemberStats(1, 5, 0));

    // Test 11: Invalid statistics updates
    assert(!auth.updateMemberStats(2, 5, 0));
    assert(!auth.updateMemberStats(99, 5, 0));
    assert(!auth.updateMemberStats(1, -1, 0));

    // Test 12: Restore statistics from saved file
    AuthenticationSystem reopened(path.string());

    user.reset(reopened.login("member", "pass"));

    Member* member = dynamic_cast<Member*>(user.get());

    assert(member && member->isGoodReader());
    assert(member->getOnTimeReturns() == 5);
    assert(member->getOverdueReturns() == 0);

    // Test 13: Windows CRLF and missing final newline
    writeFile(
        path,
        "MEMBER|1|Member|member|pass|5|0\r\n"
        "ADMIN|2|Admin|admin|pass|0|0"
    );

    user.reset(auth.login("member", "pass"));

    assert(user != nullptr);

    assert(auth.signup(
        3, "New Member", "new", "pass", "MEMBER"
    ));

    admin.reset(auth.login("admin", "pass"));

    assert(admin != nullptr);

    user.reset(auth.login("new", "pass"));

    assert(user != nullptr);

    // Test 14: Invalid or duplicate database records
    const string good =
        "MEMBER|1|Member|member|pass|5|0\n";

    const string badRecords[] =
    {
        "MEMBER|3|Bad|bad|pass|x|0\n",
        "MEMBER|3|Bad|bad|pass|0|0|\n",
        "MEMBER|1|Other|other|pass|0|0\n",
        "MEMBER|3|Other|member|pass|0|0\n",
        "ADMIN|3|Bad|bad|pass|1|0\n"
    };

    for (const string& bad : badRecords)
    {
        writeFile(path, good + bad);

        assert(!auth.signup(
            4, "New", "new", "pass", "MEMBER"
        ));

        assert(!auth.updateMemberStats(1, 6, 0));

        assert(auth.login("member", "pass") == nullptr);

        bool checkFailed = false;
        try
        {
            auth.hasAdmin();
        }
        catch (const runtime_error&)
        {
            checkFailed = true;
        }
        assert(checkFailed);

        // Original data must remain unchanged
        assert(readFile(path) == good + bad);
    }

    // Test 15: Simulated temporary-file creation failure
    writeFile(path, good);

    auto blocked = fs::path(
        path.string() + ".tmp"
    );

    assert(fs::create_directory(blocked));

    assert(!auth.signup(
        4, "New", "new", "pass", "MEMBER"
    ));

    assert(!auth.updateMemberStats(1, 6, 0));

    // Test 16: Original account data remains protected
    assert(readFile(path) == good);

    fs::remove(blocked);

    // Test 17: Recovery after file operation failure
    assert(auth.updateMemberStats(1, 6, 0));

    cout << "All AuthenticationSystem tests passed!"
         << endl;

    return 0;
}