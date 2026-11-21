#ifndef LIBRARY_H
#define LIBRARY_H

#include "LibraryItem.h" // Anish's File
#include "User.h" // Anouj's file
#include "LibraryException.h" 
// Include teammates' exception headers here once ready

class Library {
private:
  LibraryItem* items[100]; // Array of base-class pointers
  User* users[100]; // Array of base-class pointers
  int itemCount;
  int userCount;
  int nextItemId;

public:
    Library();  // Constructor
    ~Library(); // Destructor (Crucial for memory management !)

    //Item management
    void addItem(LibraryItem* item);
    void removeItem(int id);
    LibraryItem* searchItem(int id);
    void displayitems() const;

    //Brrowing and Returning
    void borrowItem(int itemId, int userId);
    void returnItem(int itemId);

    // User management
    void addUser(User* user);
    User* findUser(int id);


    //Helper getters if Kabiraj's filemanager needs them

    int getItemXCount() const { return itemCount; }
    LibraryItem* getItem(int index) const {return items[index]; }
    int getUserCount() const { return userCount; }
    User* getUserAt(int index) const { return users[index]; }
      
};
#endif
