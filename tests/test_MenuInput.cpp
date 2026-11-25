#ifdef NDEBUG
#undef NDEBUG
#endif

#include "MenuInput.h"
#include <cassert>
#include <iostream>
#include <sstream>

using namespace std;

int main()
{
    // Replaces keyboard input with predefined test values
    istringstream input(
        "Good Title\n"
        "\n"
        "   \n"
        "Bad|Title\n"
        "Bad,Title\n"
        "42\n"
        "abc\n"
        "12x\n"
        "999999999999999999999\n"
        "\n"
        "3.5\n"
        "1e999\n"
    );

    streambuf* original = cin.rdbuf(input.rdbuf());

    cin.clear();

    // Test valid text input
    string title = "Original";

    assert(MenuInput::text("", title));
    assert(title == "Good Title");

    // Test invalid text and value preservation
    for (int i = 0; i < 4; i++)
    {
        assert(!MenuInput::text("", title));
        assert(title == "Good Title");
    }

    // Test valid integer
    int number = 0;

    assert(MenuInput::number("", number));
    assert(number == 42);

    // Test invalid integers, overflow and empty input
    for (int i = 0; i < 4; i++)
    {
        assert(!MenuInput::number("", number));
        assert(number == 42);
    }

    // Test valid decimal value
    double size = 0;

    assert(MenuInput::number("", size));
    assert(size == 3.5);

    // Test decimal overflow
    assert(!MenuInput::number("", size));
    assert(size == 3.5);

    // Test end-of-file handling
    assert(!MenuInput::number("", size));
    assert(cin.eof());
    assert(size == 3.5);

    // Restores normal keyboard input
    cin.rdbuf(original);
    cin.clear();

    cout << "All MenuInput tests passed!" << endl;

    return 0;
}