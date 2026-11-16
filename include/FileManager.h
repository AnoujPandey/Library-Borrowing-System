#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Library.h"

class FileManager {
public:
    void saveItems(const Library& lib);
    void loadItems(Library& lib);

    void saveUsers(const Library& lib);
    void loadUsers(Library& lib);
};

#endif
