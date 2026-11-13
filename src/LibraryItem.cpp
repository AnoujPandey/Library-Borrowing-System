#include "LibraryItem.h"

LibraryItem::LibraryItem(int id, const string& itemTitle,
                         bool isAvailable, int borrower, int due)
    : itemId(id),
      title(itemTitle),
      available(isAvailable),
      borrowedBy(borrower),
      dueDay(due)
{
}

int LibraryItem::getItemId() const {
    return itemId;
}

string LibraryItem::getTitle() const {
    return title;
}

bool LibraryItem::isAvailable() const {
    return available;
}

void LibraryItem::setAvailable(bool status) {
    available = status;
}
int LibraryItem::getBorrowedBy() const {
    return borrowedBy;
}

int LibraryItem::getDueDay() const {
    return dueDay;
}
