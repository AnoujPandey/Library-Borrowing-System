#ifndef LIBRARY_H
#DEfine LIBRARY_H

#include "LibraryItem.h" // Anish's File
#include 'User.h" // Anouj's file
#include "LibraryException.h" 
// Include teammates' exception headers here once ready

class Library {
private:
  LibraryIteam* items[100]; // Array of base-class pointers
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
