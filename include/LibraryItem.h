
#ifndef LIBRARYITEM_H
#define LIBRARYITEM_H

#include <string>

class LibraryItem {
private:
    int itemId;
    std::string title;
    bool available;
    int borrowedBy;
    int dueDay;

};

#endif
