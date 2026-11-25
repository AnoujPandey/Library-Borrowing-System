#ifndef MENU_INPUT_H
#define MENU_INPUT_H

#include <iostream>
#include <sstream>
#include <string>
#include <cmath>

namespace MenuInput
{
    // Reads and validates text input
    inline bool text(const char* prompt, std::string& value)
    {
        std::cout << prompt;

        if (!std::getline(std::cin, value))
            return false;

        if (value.find_first_not_of(" \t") == std::string::npos ||
            value.find_first_of("|,\r\n") != std::string::npos)
        {
            std::cout << "Invalid text.\n";
            return false;
        }

        return true;
    }

    // Reads and validates numeric input
    template<class T>
    bool number(const char* prompt, T& value)
    {
        std::cout << prompt;

        std::string line;

        if (!std::getline(std::cin, line))
            return false;

        std::istringstream input(line);

        char extra;

        if (!(input >> value) ||
            (input >> extra) ||
            !std::isfinite(static_cast<double>(value)))
        {
            std::cout << "Invalid number.\n";
            return false;
        }

        return true;
    }
}

#endif