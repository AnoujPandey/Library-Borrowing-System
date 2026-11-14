#include <iostream>
#include "Book.h"

int main() {
    Book book(1, "The Alchemist", "Paulo Coelho");

    book.displayInfo();

    std::cout << "\nSaved format:\n";
    std::cout << book.toFileString() << std::endl;

    return 0;
}