#include <iostream>
#include "Book.h"

using namespace std;

int main() {
    Book book(1, "The Alchemist", "Paulo Coelho");

    book.displayInfo();
    cout << "Getter test: " << book.getAuthor() << endl;

    cout << "\nSaved format:\n";
    cout << book.toFileString() << endl;

    return 0;
}