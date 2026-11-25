#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Library.h"

class FileManager
{
public:
    // Saves all library items
    void saveItems(const Library& lib);

    // Restores all saved library items
    void loadItems(Library& lib);
};

#endif