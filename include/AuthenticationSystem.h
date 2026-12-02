#ifndef AUTHENTICATIONSYSTEM_H
#define AUTHENTICATIONSYSTEM_H

#include "User.h"
#include <string>

// Handles user registration, login and account persistence
class AuthenticationSystem
{
private:
    std::string filename;

public:
    explicit AuthenticationSystem(const std::string& fname);

    // Checks for an existing administrator; throws if account data is invalid
    bool hasAdmin() const;

    // Allows at most one administrator account
    bool signup(int id, const std::string& name,
                const std::string& username,
                const std::string& password,
                const std::string& role);

    // Caller owns the returned object; nullptr means login failed
    User* login(const std::string& username,
                const std::string& password);

    // Updates and saves a member's return statistics
    bool updateMemberStats(int id, int onTime, int overdue);
};

#endif