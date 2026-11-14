#include "Library.h"
#include <iostream>

Library::Library() : itemCount(0), userCount(0), nextItemId(1) {
    for (int i = 0; i < 100; i++) {
        items[i] = nullptr;
        users[i] = nullptr;
    }
}

Library::~Library() {
    // Free every dynamically allocated item
    for (int i = 0; i < itemCount; i++) {
        delete items[i];
        items[i] = nullptr;
    }
    // Free every dynamically allocated user
    for (int i = 0; i < userCount; i++) {
        delete users[i];
        users[i] = nullptr;
    }
}
