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

        std::string line;

        if (!std::getline(std::cin, line))
            return false;

        if (line.find_first_not_of(" \t") == std::string::npos ||
            line.find_first_of("|,\r\n") != std::string::npos)
        {
            std::cout << "Invalid text.\n";
            return false;
        }

        value = line;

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

        T parsed{};
        char extra;

        if (!(input >> parsed) ||
            (input >> extra) ||
            !std::isfinite(static_cast<double>(parsed)))
        {
            std::cout << "Invalid number.\n";
            return false;
        }

        value = parsed;

        return true;
    }
}

#endif