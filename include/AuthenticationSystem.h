#ifndef AUTHENTICATIONSYSTEM_H
#define AUTHENTICATIONSYSTEM_H

#include "User.h"
#include <string>
using namespace std;

// AuthenticationSystem handles user signup and login
class AuthenticationSystem
{
private:
    string filename;

public:
    // Constructor stores the filename
    AuthenticationSystem(string fname);

    // Registers a new user
    bool signup(int id, string name, string username,
                string password, string role);

    // Checks login details and returns the matching user
    User* login(string username, string password);

    // Updates and saves a member's return statistics
    bool updateMemberStats(int id, int onTime, int overdue);
};

#endif