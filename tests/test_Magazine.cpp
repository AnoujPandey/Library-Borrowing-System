#ifdef NDEBUG
#undef NDEBUG
#endif

#include "Magazine.h"
#include <iostream>
#include <cassert>
#include <stdexcept>

using namespace std;

int main() {

    // Test 1: Constructor
    Magazine magazine(1, "Science Today", 12);

    assert(magazine.getItemId() == 1);
    assert(magazine.getTitle() == "Science Today");
    assert(magazine.getIssueNumber() == 12);

    // Test 2: Default availability
    assert(magazine.isAvailable());
    assert(magazine.getBorrowedBy() == -1);
    assert(magazine.getDueDay() == -1);

    // Test 3: Serialization
    assert(magazine.toFileString() ==
        "MAGAZINE|1|Science Today|1|-1|-1|12");

    // Test 4: Borrowing a magazine
    magazine.borrow(101, 21000);

    assert(!magazine.isAvailable());
    assert(magazine.getBorrowedBy() == 101);
    assert(magazine.getDueDay() == 21000);

    // Test 5: Borrowed magazine serialization
    assert(magazine.toFileString() ==
        "MAGAZINE|1|Science Today|0|101|21000|12");

    // Test 6: Returning a magazine
    magazine.returnItem();

    assert(magazine.isAvailable());
    assert(magazine.getBorrowedBy() == -1);
    assert(magazine.getDueDay() == -1);

    // Test 7: Invalid issue numbers
    for (int issue : {0, -5}) {

        bool caught = false;

        try {
            Magazine invalid(2, "Invalid Magazine", issue);
        }
        catch (const invalid_argument&) {
            caught = true;
        }

        assert(caught);
    }

    // Test 8: Display magazine information
    magazine.displayInfo();

    cout << "All Magazine tests passed!" << endl;

    return 0;
}
