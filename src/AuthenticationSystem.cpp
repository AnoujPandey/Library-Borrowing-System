#include "AuthenticationSystem.h"
#include "Member.h"
#include "Admin.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdio>
#include <filesystem>

using namespace std;

// Stores account information read from the file
namespace
{
    struct Account
    {
        string role;
        int id;
        string name;
        string username;
        string password;
        int onTime;
        int overdue;
    };

    // Checks whether a number is valid
    bool readNumber(string value, int& number)
    {
        try
        {
            size_t position;
            number = stoi(value, &position);

            return position == value.length();
        }
        catch (...)
        {
            return false;
        }
    }

    // Checks whether a field contains a valid value
    bool validField(string value)
    {
        return value.find_first_not_of(" \t") != string::npos &&
               value.find('|') == string::npos &&
               value.find('\n') == string::npos &&
               value.find('\r') == string::npos;
    }

    // Reads and validates one saved account
    bool readAccount(string line, Account& account)
    {
        // Supports Windows file format
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty() || line.back() == '|')
            return false;

        stringstream ss(line);
        vector<string> fields;
        string field;

        while (getline(ss, field, '|'))
        {
            fields.push_back(field);
        }

        if (fields.size() != 7)
            return false;

        account.role = fields[0];
        account.name = fields[2];
        account.username = fields[3];
        account.password = fields[4];

        if (account.role != "ADMIN" &&
            account.role != "MEMBER")
            return false;

        if (!readNumber(fields[1], account.id))
            return false;

        if (!readNumber(fields[5], account.onTime))
            return false;

        if (!readNumber(fields[6], account.overdue))
            return false;

        if (account.id <= 0 ||
            account.onTime < 0 ||
            account.overdue < 0)
            return false;

        if (!validField(account.name) ||
            !validField(account.username) ||
            !validField(account.password))
            return false;

        return true;
    }

    // Converts account information into the saved file format
    string accountToLine(const Account& account)
    {
        return account.role + "|" +
               to_string(account.id) + "|" +
               account.name + "|" +
               account.username + "|" +
               account.password + "|" +
               to_string(account.onTime) + "|" +
               to_string(account.overdue);
    }
}

// Constructor stores the filename
AuthenticationSystem::AuthenticationSystem(string fname)
{
    filename = fname;
}

// Registers a new user
bool AuthenticationSystem::signup(
    int id, string name, string username,
    string password, string role)
{
    // Validates account ID and role
    if (id <= 0 ||
        (role != "ADMIN" && role != "MEMBER"))
        return false;

    // Validates account information
    if (!validField(name) ||
        !validField(username) ||
        !validField(password))
        return false;

    // Checks existing accounts for duplicates
    ifstream fin(filename);

    error_code ec;

    // Allows creation of a new account file
    // but rejects an existing unreadable file
    if (!fin && (filesystem::exists(filename, ec) || ec))
        return false;

    string line;
    Account account;
    bool needsNewline = false;

    if (fin.is_open())
    {
        while (getline(fin, line))
        {
            // Checks whether the last record has no newline
            needsNewline = fin.eof();

            if (readAccount(line, account))
            {
                if (account.id == id ||
                    account.username == username)
                    return false;
            }
        }

        if (fin.bad() || !fin.eof())
            return false;

        fin.close();
    }

    // Opens the file without deleting existing accounts
    ofstream fout(filename, ios::app);

    if (!fout)
        return false;

    // Creates a new account
    Account newAccount;

    newAccount.role = role;
    newAccount.id = id;
    newAccount.name = name;
    newAccount.username = username;
    newAccount.password = password;
    newAccount.onTime = 0;
    newAccount.overdue = 0;

    // Prevents account records from joining together
    if (needsNewline)
        fout << '\n';

    // Saves the new account
    fout << accountToLine(newAccount) << '\n';

    if (!fout)
        return false;

    fout.close();

    // Returns true if the account was saved successfully
    return !fout.fail();
}

// Checks login details and returns the matching user
User* AuthenticationSystem::login(
    string username, string password)
{
    // Validates login information
    if (!validField(username) ||
        !validField(password))
        return nullptr;

    ifstream fin(filename);

    if (!fin)
        return nullptr;

    string line;
    Account account;

    // Searches for the matching account
    while (getline(fin, line))
    {
        if (!readAccount(line, account))
            continue;

        if (account.username == username &&
            account.password == password)
        {
            fin.close();

            // Creates an Admin object
            if (account.role == "ADMIN")
            {
                return new Admin(
                    account.id,
                    account.name,
                    account.username,
                    account.password
                );
            }

            // Creates a Member object with saved statistics
            if (account.role == "MEMBER")
            {
                return new Member(
                    account.id,
                    account.name,
                    account.username,
                    account.password,
                    account.onTime,
                    account.overdue
                );
            }
        }
    }

    fin.close();

    // Login failed
    return nullptr;
}

// Updates and saves a member's return statistics
bool AuthenticationSystem::updateMemberStats(
    int id, int onTime, int overdue)
{
    // Validates member ID and return statistics
    if (id <= 0 || onTime < 0 || overdue < 0)
        return false;

    ifstream fin(filename);

    if (!fin)
        return false;

    vector<string> lines;
    string line;
    Account account;
    bool found = false;

    // Reads all saved accounts
    while (getline(fin, line))
    {
        if (readAccount(line, account))
        {
            // Finds and updates the matching member
            if (account.id == id &&
                account.role == "MEMBER")
            {
                account.onTime = onTime;
                account.overdue = overdue;

                line = accountToLine(account);
                found = true;
            }
        }

        // Preserves all account records
        lines.push_back(line);
    }

    if (fin.bad() || !fin.eof())
        return false;

    fin.close();

    // Returns false if the member does not exist
    if (!found)
        return false;

    // Writes updated accounts to a temporary file
    string tempFilename = filename + ".tmp";

    ofstream fout(tempFilename);

    if (!fout)
        return false;

    for (const string& savedLine : lines)
    {
        fout << savedLine << '\n';
    }

    fout.close();

    // Removes the temporary file if writing failed
    if (!fout)
    {
        remove(tempFilename.c_str());
        return false;
    }

    // Replaces the old account file with the updated file
    if (rename(tempFilename.c_str(), filename.c_str()) != 0)
    {
        remove(tempFilename.c_str());
        return false;
    }

    return true;
}