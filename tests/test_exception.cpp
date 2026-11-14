#include <iostream>
#include "ItemUnavailableException.h"

int main() {
    try {
        throw ItemUnavailableException();
    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    return 0;
}