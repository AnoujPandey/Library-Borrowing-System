#ifndef ITEM_NOT_FOUND_EXCEPTION_H
#define ITEM_NOT_FOUND_EXCEPTION_H

#include "LibraryException.h"
#include <string>

// Exception thrown when a requested library item cannot be found
class ItemNotFoundException : public LibraryException
{
public:
    explicit ItemNotFoundException(
        const std::string& msg = "Error: Library item not found!")
        : LibraryException(msg)
    {
    }
};

#endif