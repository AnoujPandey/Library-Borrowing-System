
#include <cassert>
#include <iostream>
#include "ItemUnavailableException.h"

using namespace std;

int main() {
    bool exceptionCaught = false;

    try {
        throw ItemUnavailableException();
    }
    catch (const exception& e) {
        exceptionCaught = true;

        assert(string(e.what()) ==
               "This item is currently unavailable.");
    }

    assert(exceptionCaught);

    cout << "All exception tests passed!" << endl;

    return 0;
}
