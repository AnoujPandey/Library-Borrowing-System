#include "Book.h"
#include "Ebook.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <limits>

template <typename Function>
bool throwsInvalidArgument(Function operation)
{
    try
    {
        operation();
    }
    catch (const std::invalid_argument&)
    {
        return true;
    }

    return false;
}

int main()
{
    assert(throwsInvalidArgument([] {
        Book invalid(0, "Valid title", "Author");
    }));

    assert(throwsInvalidArgument([] {
        Book invalid(1, "   ", "Author");
    }));

    assert(throwsInvalidArgument([] {
        Book invalid(1, "Valid title", "   ");
    }));

    assert(throwsInvalidArgument([] {
        Ebook invalid(2, "Valid title", "Author", "PDF", 0.0);
    }));

    assert(throwsInvalidArgument([] {
        Ebook invalid(2, "Valid title", "Author", "PDF",
                      std::numeric_limits<double>::infinity());
    }));

    assert(throwsInvalidArgument([] {
        Ebook invalid(2, "Valid title", "Author", "   ", 2.0);
    }));

    std::cout << "All validation tests passed!" << std::endl;
    return 0;
}
