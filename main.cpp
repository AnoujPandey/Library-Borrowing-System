#include "Library.h"
#include "AuthenticationSystem.h"
#include "FileManager.h"
#include "Member.h"
#include "MenuInput.h"
#include <iostream>
#include <memory>
#include <filesystem>
#include <stdexcept>
#include <string>

using namespace std;

// Reads account information and registers a user
bool registerAccount(AuthenticationSystem& auth,
                     const string& role)
{
    int id;
    string name;
    string username;
    string password;

    cout << "\n------ " << role
         << " Registration ------" << endl;

    if (!MenuInput::number("User ID: ", id))
        return false;

    if (id <= 0)
    {
        cout << "User ID must be positive." << endl;
        return false;
    }

    if (!MenuInput::text("Full name: ", name))
        return false;

    cout << "Username: ";

    if (!getline(cin, username))
        return false;

    cout << "Password: ";

    if (!getline(cin, password))
        return false;

    if (auth.signup(id, name, username, password, role))
    {
        cout << "Registration successful!" << endl;
        return true;
    }

    cout << "Registration failed. Check account information, "
         << "duplicates or account file access." << endl;

    return false;
}

// Authenticates a user and starts a library session
void loginUser(AuthenticationSystem& auth,
               FileManager& manager)
{
    string username;
    string password;

    cout << "\n------ Login ------" << endl;

    cout << "Username: ";

    if (!getline(cin, username))
        return;

    cout << "Password: ";

    if (!getline(cin, password))
        return;

    // Automatically manages the authenticated user
    unique_ptr<User> user(
        auth.login(username, password)
    );

    if (!user)
    {
        cout << "Login failed. Invalid credentials "
             << "or account file unavailable." << endl;

        return;
    }

    // Loads saved items for the current session
    Library lib;

    manager.loadItems(lib);

    // Transfers user ownership to Library
    User* currentUser = user.get();

    lib.addUser(currentUser);
    user.release();

    // Identifies whether the logged-in user is a Member
    Member* member = dynamic_cast<Member*>(currentUser);

    int previousOnTime = 0;
    int previousOverdue = 0;

    if (member)
    {
        previousOnTime = member->getOnTimeReturns();
        previousOverdue = member->getOverdueReturns();
    }

    cout << "\nWelcome, "
         << currentUser->getName() << "!" << endl;

    // Runtime polymorphism selects Admin or Member menu
    currentUser->showMenu(lib);

    // Saves item information after the session
    manager.saveItems(lib);

    // Saves updated Member statistics
    if (member &&
        (member->getOnTimeReturns() != previousOnTime ||
         member->getOverdueReturns() != previousOverdue))
    {
        if (!auth.updateMemberStats(
                member->getUserId(),
                member->getOnTimeReturns(),
                member->getOverdueReturns()))
        {
            throw runtime_error(
                "Items were saved, but member statistics "
                "could not be saved."
            );
        }
    }

    cout << "Session data saved successfully." << endl;
}

// Main program
int main(int argc, char* argv[])
{
    try
    {
        // Creates the data directory when necessary
        filesystem::create_directories("data");

        AuthenticationSystem auth("data/users.txt");
        FileManager manager;

        // Separate local administrator setup operation
        if (argc == 2 && string(argv[1]) == "--create-admin")
        {
            if (auth.hasAdmin())
            {
                cerr << "Error: An administrator account already exists.\n"
                     << "Only one administrator account is allowed.\n"
                     << "Please log in using your existing administrator credentials."
                     << endl;

                return 1;
            }

            return registerAccount(auth, "ADMIN") ? 0 : 1;
        }

        if (argc != 1)
        {
            cerr << "Invalid command-line arguments." << endl;
            return 1;
        }

        cout << "\n------------------------------" << endl;
        cout << "    LIBRARY BORROWING SYSTEM" << endl;
        cout << "------------------------------" << endl;

        while (true)
        {
            cout << "\n------ Main Menu ------" << endl;
            cout << "1. Register as Member" << endl;
            cout << "2. Login" << endl;
            cout << "3. Exit" << endl;
            cout << "-----------------------" << endl;

            int choice;

            if (!MenuInput::number("Choice: ", choice))
            {
                if (!cin)
                    break;

                continue;
            }

            switch (choice)
            {
                case 1:
                    registerAccount(auth, "MEMBER");
                    break;

                case 2:
                    loginUser(auth, manager);
                    break;

                case 3:
                    cout << "\nThank you for using the Library Borrowing System!"
                         << endl;

                    return 0;

                default:
                    cout << "Invalid choice." << endl;
            }
        }
    }
    catch (const exception& e)
    {
        cerr << "System error: "
             << e.what() << endl;

        return 1;
    }

    return 0;
}