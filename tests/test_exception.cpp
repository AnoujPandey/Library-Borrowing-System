#include <iostream>
#include "ItemUnavailableException.h"

using namespace std;

int main() {
    try {
        throw ItemUnavailableException();
    }
    catch (const exception& e) {
        cout << e.what() << endl;
    }

    return 0;
}