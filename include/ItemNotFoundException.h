#ifndef ITEM_NOT_FOUND_EXCEPTION_H
#define ITEM_NOT_FOUND_EXCEPTION_H

#include "LibraryException.h"

// Exception thrown when a requested library item cannot be found
class ItemNotFoundException : public LibraryException
{
public:
    explicit ItemNotFoundException(
        const std::string& message = "Error: Library item not found!")
        : LibraryException(message)
    {
    }
};

#endif