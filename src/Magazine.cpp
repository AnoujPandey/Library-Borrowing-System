#include "Magazine.h"
#include <iostream>
#include <sstream>
using namespace std;

Magazine::Magazine(int id, string title, int issue) : LibraryItem(id, title), issueNumber(issue) {}

void Magazine::displayInfo() const{
    cout << "Magazine ID: " << getItemId() << endl;
    cout << "Title: " << getTitle() << endl;
    cout << "Issue Number: " << issueNumber << endl;
    cout << "Available: " << (isAvailable() ? "Yes" : "No") << endl;
}

string Magazine::toFileString() const {
    stringstream ss;

    ss << "MAGAZINE,"
       << getItemId() << ","
       << getTitle() << ","
       << issueNumber;

    return ss.str();
}

int Magazine::getIssueNumber() const {
    return issueNumber;
}