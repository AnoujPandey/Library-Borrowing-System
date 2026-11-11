#include "Book.h"

Book::Book(int id, const string& title, const string& author)
    : LibraryItem(id, title),
      author(author)
{
}