#ifdef NDEBUG
#undef NDEBUG
#endif

#include "Library.h"
#include "Book.h"
#include "Magazine.h"
#include "Ebook.h"
#include "Member.h"
#include "Admin.h"
#include "ItemNotFoundException.h"
#include "ItemUnavailableException.h"
#include <cassert>
#include <chrono>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

using namespace std;

// Checks that an operation throws the expected exception.
template<class Exception, class Operation>
void expectException(Operation operation)
{
    bool caught = false;
    try
    {
        operation();
    }
    catch (const Exception&)
    {
        caught = true;
    }
    assert(caught);
}

int main()
{
    Library lib;

    // Empty library and invalid indexes.
    assert(lib.getItemXCount() == 0);
    assert(lib.getUserCount() == 0);
    assert(lib.searchItem(1) == nullptr);
    assert(lib.findUser(101) == nullptr);
    assert(lib.getItem(-1) == nullptr);
    assert(lib.getUserAt(0) == nullptr);

    // Add and search all three item types.
    lib.addItem(new Book(1, "Clean Code", "Robert Martin"));
    lib.addItem(new Magazine(2, "TIME", 12));
    lib.addItem(new Ebook(3, "C++ Programming", "Author", "PDF", 12.5));

    assert(lib.getItemXCount() == 3);
    assert(dynamic_cast<Book*>(lib.searchItem(1)) != nullptr);
    assert(dynamic_cast<Magazine*>(lib.searchItem(2)) != nullptr);
    assert(dynamic_cast<Ebook*>(lib.searchItem(3)) != nullptr);
    assert(lib.getItem(0) == lib.searchItem(1));
    assert(lib.getItem(3) == nullptr);

    // Library takes ownership only after successful insertion.
    auto duplicate = make_unique<Book>(1, "Duplicate", "Author");
    expectException<LibraryException>([&] {
        lib.addItem(duplicate.get());
    });
    expectException<invalid_argument>([&] {
        lib.addItem(nullptr);
    });
    assert(lib.getItemXCount() == 3);

    // Add users and reject duplicate IDs and usernames.
    auto* member = new Member(101, "Reader", "reader", "pass", 4, 0);
    lib.addUser(member);
    lib.addUser(new Admin(1, "Admin", "admin", "pass"));
    assert(lib.getUserCount() == 2);
    assert(lib.findUser(101) == member);
    assert(lib.getUserAt(0) == member);
    assert(lib.getUserAt(2) == nullptr);

    auto sameId = make_unique<Member>(101, "Other", "other", "pass");
    auto sameName = make_unique<Member>(102, "Other", "reader", "pass");
    expectException<LibraryException>([&] { lib.addUser(sameId.get()); });
    expectException<LibraryException>([&] { lib.addUser(sameName.get()); });
    expectException<invalid_argument>([&] { lib.addUser(nullptr); });
    assert(lib.getUserCount() == 2);

    // Reject unknown items, unknown users and administrator borrowing.
    expectException<ItemNotFoundException>([&] { lib.borrowItem(99, 101); });
    expectException<LibraryException>([&] { lib.borrowItem(1, 999); });
    expectException<LibraryException>([&] { lib.borrowItem(1, 1); });
    expectException<ItemNotFoundException>([&] { lib.returnItem(99); });
    expectException<LibraryException>([&] { lib.returnItem(1); });

    // Borrow an item and verify the 14-day due date.
    auto currentDay = [] {
        return static_cast<int>(
            chrono::duration_cast<chrono::hours>(
                chrono::system_clock::now().time_since_epoch()).count() / 24);
    };

    int beforeBorrow = currentDay();
    lib.borrowItem(1, 101);
    int afterBorrow = currentDay();
    LibraryItem* book = lib.searchItem(1);
    assert(!book->isAvailable());
    assert(book->getBorrowedBy() == 101);
    assert(book->getDueDay() >= beforeBorrow + 14);
    assert(book->getDueDay() <= afterBorrow + 14);

    // Borrowed items cannot be borrowed again or removed.
    expectException<ItemUnavailableException>([&] { lib.borrowItem(1, 101); });
    expectException<LibraryException>([&] { lib.removeItem(1); });
    assert(lib.getItemXCount() == 3);

    // Returning on time unlocks Good Reader status.
    assert(!member->isGoodReader());
    lib.returnItem(1);
    assert(book->isAvailable());
    assert(book->getBorrowedBy() == -1);
    assert(book->getDueDay() == -1);
    assert(member->getOnTimeReturns() == 5);
    assert(member->getOverdueReturns() == 0);
    assert(member->isGoodReader());

    // Restore an already overdue loan and verify its return statistics.
    lib.searchItem(2)->borrow(101, currentDay() - 1);
    lib.returnItem(2);
    assert(lib.searchItem(2)->isAvailable());
    assert(member->getOnTimeReturns() == 5);
    assert(member->getOverdueReturns() == 1);
    assert(!member->isGoodReader());

    // Remove an available item and check that the array is compacted.
    lib.removeItem(1);
    assert(lib.searchItem(1) == nullptr);
    assert(lib.getItemXCount() == 2);
    assert(lib.getItem(0)->getItemId() == 2);
    assert(lib.getItem(1)->getItemId() == 3);
    assert(lib.getItem(2) == nullptr);
    expectException<ItemNotFoundException>([&] { lib.removeItem(99); });

    // Verify both fixed-size capacity limits.
    Library full;
    for (int id = 1; id <= 100; ++id)
    {
        full.addItem(new Book(id, "Book", "Author"));
        full.addUser(new Member(id, "Member", "user" + to_string(id), "pass"));
    }

    auto extraItem = make_unique<Book>(101, "Extra", "Author");
    auto extraUser = make_unique<Member>(101, "Extra", "extra", "pass");
    expectException<LibraryFullException>([&] { full.addItem(extraItem.get()); });
    expectException<LibraryFullException>([&] { full.addUser(extraUser.get()); });
    assert(full.getItemXCount() == 100);
    assert(full.getUserCount() == 100);

    cout << "All Library tests passed!" << endl;
    return 0;
}
