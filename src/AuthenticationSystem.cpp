#include "AuthenticationSystem.h"
#include "Member.h"
#include "Admin.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <set>
#include <filesystem>
#include <stdexcept>

using namespace std;

namespace
{
    // Stores one account from the user file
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

    // Validates text fields before saving or loading
    bool validField(const string& value)
    {
        return value.find_first_not_of(" \t") != string::npos &&
               value.find_first_of("|\r\n") == string::npos;
    }

    // Converts a complete string into an integer
    bool readNumber(const string& value, int& number)
    {
        try
        {
            size_t position;
            number = stoi(value, &position);

            return position == value.length();
        }
        catch (const invalid_argument&)
        {
            return false;
        }
        catch (const out_of_range&)
        {
            return false;
        }
    }

    // Parses and validates one saved account
    bool readAccount(string line, Account& account)
    {
        // Supports Windows CRLF files
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty() || line.back() == '|')
            return false;

        stringstream ss(line);
        vector<string> fields;
        string field;

        while (getline(ss, field, '|'))
            fields.push_back(field);

        if (fields.size() != 7)
            return false;

        account.role = fields[0];
        account.name = fields[2];
        account.username = fields[3];
        account.password = fields[4];

        if (account.role != "ADMIN" &&
            account.role != "MEMBER")
            return false;

        if (!readNumber(fields[1], account.id) ||
            !readNumber(fields[5], account.onTime) ||
            !readNumber(fields[6], account.overdue))
            return false;

        if (account.id <= 0 ||
            account.onTime < 0 ||
            account.overdue < 0)
            return false;

        if (account.role == "ADMIN" &&
            (account.onTime != 0 || account.overdue != 0))
            return false;

        return validField(account.name) &&
               validField(account.username) &&
               validField(account.password);
    }

    // Converts one account into the seven-field format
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

    // Loads all accounts and rejects an inconsistent database
    bool loadAccounts(const string& filename,
                      vector<Account>& accounts,
                      bool allowMissing)
    {
        accounts.clear();

        ifstream fin(filename);

        if (!fin)
        {
            error_code ec;

            bool exists = filesystem::exists(filename, ec);

            return allowMissing && !ec && !exists;
        }

        set<int> ids;
        set<string> usernames;

        string line;

        while (getline(fin, line))
        {
            // Ignores blank lines
            if (line.find_first_not_of(" \t\r") == string::npos)
                continue;

            Account account;

            if (!readAccount(line, account))
                return false;

            // Rejects duplicate IDs or usernames already in the file
            if (!ids.insert(account.id).second ||
                !usernames.insert(account.username).second)
                return false;

            accounts.push_back(account);
        }

        return fin.eof() && !fin.bad();
    }

    // Saves all accounts before replacing the original file
    bool saveAccounts(const string& filename,
                      const vector<Account>& accounts)
    {
        string tempFilename = filename + ".tmp";

        ofstream fout(tempFilename);

        if (!fout)
            return false;

        for (const Account& account : accounts)
            fout << accountToLine(account) << '\n';

        fout.close();

        error_code ec;

        if (fout.fail())
        {
            filesystem::remove(tempFilename, ec);
            return false;
        }

        // Replaces the original only after writing succeeds
        filesystem::rename(tempFilename, filename, ec);

        if (ec)
        {
            filesystem::remove(tempFilename, ec);
            return false;
        }

        return true;
    }
}

// Constructor initializes the account filename
AuthenticationSystem::AuthenticationSystem(const string& fname)
    : filename(fname)
{
    if (filename.empty())
        throw invalid_argument("Account filename cannot be empty.");
}

// Registers a new account
bool AuthenticationSystem::signup(
    int id, const string& name,
    const string& username,
    const string& password,
    const string& role)
{
    if (id <= 0 ||
        (role != "ADMIN" && role != "MEMBER"))
        return false;

    if (!validField(name) ||
        !validField(username) ||
        !validField(password))
        return false;

    vector<Account> accounts;

    // A missing file is allowed for the first registration
    if (!loadAccounts(filename, accounts, true))
        return false;

    // Checks for duplicate accounts
    for (const Account& account : accounts)
    {
        if (account.id == id ||
            account.username == username)
            return false;
    }

    // New accounts start with zero return statistics
    accounts.push_back({
        role, id, name, username, password, 0, 0
    });

    return saveAccounts(filename, accounts);
}

// Authenticates a user and restores the correct derived object
User* AuthenticationSystem::login(
    const string& username,
    const string& password)
{
    if (!validField(username) ||
        !validField(password))
        return nullptr;

    vector<Account> accounts;

    if (!loadAccounts(filename, accounts, false))
        return nullptr;

    // Searches for matching login details
    for (const Account& account : accounts)
    {
        if (account.username != username ||
            account.password != password)
            continue;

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
        return new Member(
            account.id,
            account.name,
            account.username,
            account.password,
            account.onTime,
            account.overdue
        );
    }

    return nullptr;
}

// Updates and saves the return statistics of an existing member
bool AuthenticationSystem::updateMemberStats(
    int id, int onTime, int overdue)
{
    if (id <= 0 ||
        onTime < 0 ||
        overdue < 0)
        return false;

    vector<Account> accounts;

    if (!loadAccounts(filename, accounts, false))
        return false;

    // Finds and updates the matching member
    for (Account& account : accounts)
    {
        if (account.id == id &&
            account.role == "MEMBER")
        {
            account.onTime = onTime;
            account.overdue = overdue;

            return saveAccounts(filename, accounts);
        }
    }

    return false;
}