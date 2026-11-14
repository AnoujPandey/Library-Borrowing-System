#ifndef LIBRARY_H
#define LIBRARY_H

#include "LibraryItem.h" // Anish's file
#include "User.h"        // Anouj's file
#include "LibraryException.h"
// Include teammates' exception headers here once ready

class Library {
private:
    LibraryItem* items[100]; // Array of base-class pointers
    User* users[100];        // Array of base-class pointers
    int itemCount;           //
    int userCount;           //
    int nextItemId;          //

public:
    Library();               // Constructor
    ~Library();              // Destructor (Crucial for memory management!)

    // Item management
    void addItem(LibraryItem* item); //
    void removeItem(int id);         //[cite: 1]
    LibraryItem* searchItem(int id); //[cite: 1]
    void displayItems() const;       //[cite: 1]

    // Borrowing & Returning
    void borrowItem(int itemId, int userId); //[cite: 1]
    void returnItem(int itemId);             //[cite: 1]

    // User management
    void addUser(User* user);        //[cite: 1]
    User* findUser(int id);          //[cite: 1]
    
    // Helper getters if Kabiraj's FileManager needs them
    int getItemCount() const { return itemCount; }
    LibraryItem* getItemAt(int index) const { return items[index]; }
    int getUserCount() const { return userCount; }
    User* getUserAt(int index) const { return users[index]; }
};

#endif
