#include <cassert>
#include <iostream>
#include <string>
#include "Member.h"

using namespace std;

int main()
{
    // Test 1: Normal constructor
    Member member(
        101, "Anouj", "anouj123", "password123"
    );

    assert(member.getUserId() == 101);
    assert(member.getName() == "Anouj");
    assert(member.getUsername() == "anouj123");

    assert(member.getOnTimeReturns() == 0);
    assert(member.getOverdueReturns() == 0);
    assert(member.isGoodReader() == false);

    // Test 2: On-time return counter
    for (int i = 0; i < 5; i++)
    {
        member.recordOnTimeReturn();
    }

    assert(member.getOnTimeReturns() == 5);
    assert(member.isGoodReader() == true);

    // Test 3: Overdue return counter
    member.recordOverdueReturn();

    assert(member.getOverdueReturns() == 1);
    assert(member.isGoodReader() == false);

    // Test 4: Restored constructor
    Member restoredMember(
        102, "Test Member", "test123", "pass123", 6, 0
    );

    assert(restoredMember.getUserId() == 102);
    assert(restoredMember.getOnTimeReturns() == 6);
    assert(restoredMember.getOverdueReturns() == 0);
    assert(restoredMember.isGoodReader() == true);

    // Test 5: Restored member with overdue returns
    Member overdueMember(
        103, "Late Member", "late123", "pass123", 5, 1
    );

    assert(overdueMember.isGoodReader() == false);

    // Test 6: Member serialization
    assert(restoredMember.toFileString() ==
           "MEMBER|102|Test Member|test123|pass123|6|0");

    // Test 7: Password verification
    assert(member.checkPassword("password123"));
    assert(!member.checkPassword("wrong"));

    cout << "All Member class tests passed!" << endl;

    return 0;
}