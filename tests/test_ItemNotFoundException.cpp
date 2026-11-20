#include <cassert>
#include <iostream>
#include <string>
#include "ItemNotFoundException.h"

using namespace std;

int main()
{
    bool exceptionCaught = false;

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

    cout << "All ItemNotFoundException tests passed!" << endl;

    return 0;
}