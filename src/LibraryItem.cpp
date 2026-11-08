#include "LibraryItem.h"

LibraryItem::LibraryItem(int id, const std::string& itemTitle,
                         bool isAvailable, int borrower, int due)
    : itemId(id),
      title(itemTitle),
      available(isAvailable),
      borrowedBy(borrower),
      dueDay(due)
{
}