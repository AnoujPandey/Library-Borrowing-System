#include <cassert>
#include <iostream>
#include <string>
#include "ItemNotFoundException.h"

using namespace std;

int main()
{
    bool exceptionCaught = false;

    // Test 1: Default error message
    try
    {
        throw ItemNotFoundException();
    }
    catch (const ItemNotFoundException& e)
    {
        exceptionCaught = true;

        assert(string(e.what()) ==
               "Error: Library item not found!");
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    // Test 2: Custom message and inheritance
    try
    {
        throw ItemNotFoundException("Invalid item ID");
    }
    catch (const LibraryException& e)
    {
        exceptionCaught = true;

        assert(string(e.what()) == "Invalid item ID");
    }

    assert(exceptionCaught);

    cout << "All ItemNotFoundException tests passed!" << endl;

    return 0;
}