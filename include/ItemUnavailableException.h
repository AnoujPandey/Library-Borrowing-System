#ifndef ITEMUNAVAILABLEEXCEPTION_H
#define ITEMUNAVAILABLEEXCEPTION_H

#include <exception>

class ItemUnavailableException : public std::exception {
public:
    const char* what() const noexcept override {
        return "This item is currently unavailable.";
    }
};

#endif