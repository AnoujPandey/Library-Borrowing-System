#include "LibraryItem.h"
#include "ItemUnavailableException.h"
#include "LibraryException.h"
#include <stdexcept>

using namespace std;

// Constructor initializes and validates item information
LibraryItem::LibraryItem(int id, const string& itemTitle,
                         bool isAvailable, int borrower, int due)
    : itemId(id),
      title(itemTitle),
      available(isAvailable),
      borrowedBy(borrower),
      dueDay(due)
{
    if (id <= 0)
        throw invalid_argument("Item ID must be positive.");

    if (title.find_first_not_of(" \t") == string::npos ||
        title.find_first_of("|\r\n") != string::npos)
        throw invalid_argument("Invalid item title.");

    // Validates the borrowing state
    if ((available && (borrowedBy != -1 || dueDay != -1)) ||
        (!available && (borrowedBy <= 0 || dueDay < 0)))
    {
        throw invalid_argument("Invalid borrowing state.");
    }
}

// Returns the item ID
int LibraryItem::getItemId() const
{
    return itemId;
}

// Returns the item title
string LibraryItem::getTitle() const
{
    return title;
}

// Checks item availability
bool LibraryItem::isAvailable() const
{
    return available;
}

// Returns the borrower's ID
int LibraryItem::getBorrowedBy() const
{
    return borrowedBy;
}

// Returns the due day
int LibraryItem::getDueDay() const
{
    return dueDay;
}

// Marks an item as borrowed
void LibraryItem::borrow(int userId, int due)
{
    if (userId <= 0 || due < 0)
    {
        throw invalid_argument(
            "Invalid borrower or due day."
        );
    }

    if (!available)
        throw ItemUnavailableException();

    available = false;
    borrowedBy = userId;
    dueDay = due;
}

// Marks an item as returned
void LibraryItem::returnItem()
{
    if (available)
        throw LibraryException("Item has not been borrowed.");

    available = true;
    borrowedBy = -1;
    dueDay = -1;
}
