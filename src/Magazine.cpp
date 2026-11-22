#include "Magazine.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace std;

Magazine::Magazine(int id, string title, int issue) : LibraryItem(id, title), issueNumber(issue) {
    if (issue <= 0) {
        throw invalid_argument(
            "Magazine issue number must be positive"
        );
    }
}

void Magazine::displayInfo() const{
    cout << "Magazine ID: " << getItemId() << endl;
    cout << "Title: " << getTitle() << endl;
    cout << "Issue Number: " << issueNumber << endl;
    cout << "Available: " << (isAvailable() ? "Yes" : "No") << endl;

    if (!isAvailable()) {
        cout << "Borrowed By: " << getBorrowedBy() << endl;
        cout << "Due Day: " << getDueDay() << endl;
    }
}

string Magazine::toFileString() const {
    stringstream ss;

    ss << "MAGAZINE,"
       << getItemId() << ","
       << getTitle() << ","
       << issueNumber << ","
       << isAvailable() << ","
       << getBorrowedBy() << ","
       << getDueDay();

    return ss.str();
}

int Magazine::getIssueNumber() const {
    return issueNumber;
}