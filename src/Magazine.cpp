#include "Magazine.h"
#include <iostream>
#include <stdexcept>

using namespace std;

// Constructor initializes magazine information
Magazine::Magazine(int id, string title, int issue)
    : LibraryItem(id, title), issueNumber(issue)
{
    if (issue <= 0)
        throw invalid_argument(
            "Magazine issue number must be positive."
        );
}

// Displays magazine information
void Magazine::displayInfo() const
{
    cout << "Magazine ID: " << getItemId() << endl;
    cout << "Title: " << getTitle() << endl;
    cout << "Issue Number: " << issueNumber << endl;
    cout << "Available: "
         << (isAvailable() ? "Yes" : "No") << endl;

    if (!isAvailable())
    {
        cout << "Borrowed By: " << getBorrowedBy() << endl;
        cout << "Due Day: " << getDueDay() << endl;
    }
}

// Converts magazine information into a saved string
string Magazine::toFileString() const
{
    return "MAGAZINE|" +
           to_string(getItemId()) + "|" +
           getTitle() + "|" +
           to_string(isAvailable()) + "|" +
           to_string(getBorrowedBy()) + "|" +
           to_string(getDueDay()) + "|" +
           to_string(issueNumber);
}

// Returns the issue number
int Magazine::getIssueNumber() const
{
    return issueNumber;
}