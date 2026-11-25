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
static bool readNumber(string value, int& number)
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

// Reads and validates one saved account
static bool readAccount(string line, Account& account)
{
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

    if (account.name.empty() ||
        account.username.empty() ||
        account.password.empty())
        return false;

    return true;
}

// Converts account information into the saved file format
static string accountToLine(Account account)
{
    return account.role + "|" +
           to_string(account.id) + "|" +
           account.name + "|" +
           account.username + "|" +
           account.password + "|" +
           to_string(account.onTime) + "|" +
           to_string(account.overdue);
}

// Checks whether a field contains a valid value
static bool validField(string value)
{
    return !value.empty() &&
           value.find('|') == string::npos &&
           value.find('\n') == string::npos &&
           value.find('\r') == string::npos;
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
    if (id <= 0 ||
        (role != "ADMIN" && role != "MEMBER"))
        return false;

    if (!validField(name) ||
        !validField(username) ||
        !validField(password))
        return false;

    // Checks existing accounts for duplicates
    ifstream fin(filename);

    error_code ec;

    if (!fin && (filesystem::exists(filename, ec) || ec))
    {
        return false;
    }

    string line;
    Account account;

    while (getline(fin, line))
    {
        if (readAccount(line, account))
        {
            if (account.id == id ||
                account.username == username)
            {
                return false;
            }
        }
    }

    if (fin.bad())
        return false;

    fin.close();

    // Opens the file without deleting existing accounts
    ofstream fout(filename, ios::app);

    if (!fout)
        return false;

    Account newAccount;

    newAccount.role = role;
    newAccount.id = id;
    newAccount.name = name;
    newAccount.username = username;
    newAccount.password = password;
    newAccount.onTime = 0;
    newAccount.overdue = 0;

    // Saves the new account
    fout << accountToLine(newAccount) << endl;

    if (!fout)
        return false;

    fout.close();

    return !fout;
}

// Checks login details and returns the matching user
User* AuthenticationSystem::login(
    string username, string password)
{
    ifstream fin(filename);

    if (!fin)
        return nullptr;

    string line;
    Account account;

    while (getline(fin, line))
    {
        if (readAccount(line, account))
        {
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
    }

    fin.close();

    return nullptr;
}

// Updates and saves a member's return statistics
bool AuthenticationSystem::updateMemberStats(
    int id, int onTime, int overdue)
{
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
            if (account.id == id &&
                account.role == "MEMBER")
            {
                account.onTime = onTime;
                account.overdue = overdue;

                line = accountToLine(account);

                found = true;
            }
        }

        lines.push_back(line);
    }

    if (fin.bad())
        return false;

    fin.close();

    if (!found)
        return false;

    // Writes updated accounts to a temporary file
    string tempFilename = filename + ".tmp";

    ofstream fout(tempFilename);

    if (!fout)
        return false;

    for (string savedLine : lines)
    {
        fout << savedLine << endl;
    }

    fout.close();

    if (!fout)
    {
        remove(tempFilename.c_str());
        return false;
    }

    // Replaces the old file with the updated file
    if (rename(tempFilename.c_str(), filename.c_str()) != 0)
    {
        remove(tempFilename.c_str());
        return false;
    }

    return true;
}