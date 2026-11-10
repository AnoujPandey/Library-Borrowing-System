#ifndef LIBRARY_EXCEPTION-H
#define LIBRARY_EXCEPTION_H

#include <exception>
#include <string>

// 1. The Base Error Manager
class LibraryException : public std:: exception {
protected:
    std::string message;// Stores the specific error text[cite:1]
public:
    LibraryException(const std::string& msg) :message(msg) {} 
    
    // This tells the program what text to print when the error happens
    const char* what() const noexcept override {
        return message.c_str();
    }
};
 // 2. The Specific Error for reaching the 100-item limit
class LibraryFullException : public LibraryException {
public:
    LibraryFullException(const std::string& msg= "Error: Library capacity limit reached!") 
        :LibraryException(msg) {}
    };


    #endif