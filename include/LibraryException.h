#ifndef LIBRARY_EXCEPTION_H
#define LIBRARY_EXCEPTION_H

#include <exception>
#include <string>

class LibraryException : public std::exception {
protected:
    std::string message;

public:
    explicit LibraryException(const std::string& msg) : message(msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class LibraryFullException : public LibraryException {
public:
    explicit LibraryFullException(const std::string& msg = "Error: Library capacity limit reached!")
        : LibraryException(msg) {}
};

#endif
