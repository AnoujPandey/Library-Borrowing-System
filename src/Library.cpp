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
// 2. ITEM MANAGEMENT (Add, Search, Display, Remove)

// Adds a new Book or Magazine pointer into the library's items array
void Library::addItem(LibraryItem* item) {
	//Capacity check : Our array size is fixed at 100
	if (itemCount >=100) {
        delete item; // Delete the rejected item so its memory isnot leaked!
        throw LibraryFullException("Cannot add item: Library is full (Max 100).");
	}
    // Store the pointer at the next open index , then increment itemCount by 1
    items[itemCount++] = item;
    nextItemId++; // Keep track of the next available ID.
}
// Searches for an item n=by its ID and returns a pointer to it
LibraryItem* Library::searchItem(int id) {
	for (int i = 0; i < itemCount; i++) {
        if (items[i]->getItemId() == id) {
			return item[i]; // Match found! Return the pointer immediately
		}
	}
    // If the loop finishes without returning, the ID does not exist.
    // [TEAMMATE CODE - ANOUJ]: Uncomment the line below once you include ItemNotFoundException.h
    // throw ItemNotFoundException("Item with ID " + std::to_string(id) + " not found.");
    
    throw LibraryException("Item with ID " + std::to_string(id) + " not found."); // Temporary fallback
}

// 3. USER MANAGEMENT (Add & Find)
// =========================================================================

// Adds a new Admin or Member pointer into the users array[cite: 1]
void Library::addUser(User* user) {[cite: 1]
    if (userCount >= 100) {[cite: 1]
        delete user; // Prevent memory leak if array is full
        throw LibraryFullException("Cannot add user: User limit reached (Max 100).");
    }
    users[userCount++] = user; // Store pointer and increment userCount
}

// Finds a user by ID and returns their pointer (or nullptr if not found)[cite: 1]
User* Library::findUser(int id) {[cite: 1]
    for (int i = 0; i < userCount; i++) {
        if (users[i]->getUserId() == id) {[cite: 1]
            return users[i]; // User found
        }
    }
    return nullptr; // User not found
}
   

