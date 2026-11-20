
#include <cassert>
#include <iostream>
#include "Book.h"

using namespace std;

int main() {
    Book book(1, "The Alchemist", "Paulo Coelho");

    // Test inherited LibraryItem getters
    assert(book.getItemId() == 1);
    assert(book.getTitle() == "The Alchemist");
    assert(book.isAvailable());

    // Test Book getter
    assert(book.getAuthor() == "Paulo Coelho");

    // Test serialization
    assert(book.toFileString() ==
           "BOOK|1|The Alchemist|1|-1|-1|Paulo Coelho");

    cout << "All Book tests passed!" << endl;

    return 0;
}
