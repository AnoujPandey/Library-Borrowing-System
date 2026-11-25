#ifdef NDEBUG
#undef NDEBUG
#endif

#include "Member.h"
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>

using namespace std;

// Verifies that negative statistics are rejected
void expectInvalidStats(int onTime, int overdue)
{
    bool caught = false;

    try
    {
        Member invalid(
            101, "Test", "test", "pass",
            onTime, overdue
        );
    }
    catch (const invalid_argument&)
    {
        caught = true;
    }

    assert(caught);
}

int main()
{
    // Test inheritance
    static_assert(is_base_of<User, Member>::value);

    // Test normal constructor
    Member member(
        101, "Test Member", "member", "pass"
    );

    assert(member.getUserId() == 101);
    assert(member.getName() == "Test Member");
    assert(member.getUsername() == "member");

    assert(member.getOnTimeReturns() == 0);
    assert(member.getOverdueReturns() == 0);
    assert(!member.isGoodReader());

    // Test password checking
    assert(member.checkPassword("pass"));
    assert(!member.checkPassword("wrong"));

    // Test Good Reader boundary: four returns
    for (int i = 0; i < 4; i++)
    {
        member.recordOnTimeReturn();
    }

    assert(member.getOnTimeReturns() == 4);
    assert(!member.isGoodReader());

    // Test Good Reader boundary: five returns
    member.recordOnTimeReturn();

    assert(member.getOnTimeReturns() == 5);
    assert(member.isGoodReader());

    // Test overdue return
    member.recordOverdueReturn();

    assert(member.getOverdueReturns() == 1);
    assert(!member.isGoodReader());

    // Additional on-time returns do not remove overdue records
    member.recordOnTimeReturn();

    assert(!member.isGoodReader());

    // Test restored constructor
    Member restored(
        102, "Restored", "reader", "pass", 6, 0
    );

    assert(restored.getOnTimeReturns() == 6);
    assert(restored.getOverdueReturns() == 0);
    assert(restored.isGoodReader());

    // Test restored member with overdue returns
    Member late(
        103, "Late", "late", "pass", 5, 1
    );

    assert(!late.isGoodReader());

    // Test polymorphic serialization
    const User& user = restored;

    assert(user.toFileString() ==
           "MEMBER|102|Restored|reader|pass|6|0");

    assert(member.toFileString() ==
           "MEMBER|101|Test Member|member|pass|6|1");

    // Test invalid return statistics
    expectInvalidStats(-1, 0);
    expectInvalidStats(0, -1);

    cout << "All Member class tests passed!" << endl;

    return 0;
}