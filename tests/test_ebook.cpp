#include <cassert>
#include <iostream>
#include "Ebook.h"

using namespace std;

int main() {

    Ebook ebook(101, "Clean Code", "Robert Martin", "PDF", 5.5);

    // Test inherited LibraryItem getters
    assert(ebook.getItemId() == 101);
    assert(ebook.getTitle() == "Clean Code");
    assert(ebook.isAvailable());

    // Test Ebook getters
    assert(ebook.getAuthor() == "Robert Martin");
    assert(ebook.getFileFormat() == "PDF");
    assert(ebook.getFileSizeMB() == 5.5);

    // Test serialization
    assert(ebook.toFileString() ==
           "EBOOK|101|Clean Code|1|-1|-1|Robert Martin|PDF|5.500000");

    cout << "All Ebook tests passed!" << endl;

    return 0;
}
