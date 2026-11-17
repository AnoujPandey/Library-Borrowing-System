
#ifndef FILE_IO_EXCEPTION_H
#define FILE_IO_EXCEPTION_H

#include "LibraryException.h"

class FileIOException : public LibraryException {
public:
    explicit FileIOException(const std::string& message)
        : LibraryException(message) {
    }
};

#endif
