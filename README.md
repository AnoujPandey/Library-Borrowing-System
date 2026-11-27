# Library Borrowing System

C++ OOP II group project — a command-line library borrowing system.

## My Contributions — Anish Kafle

My individual work on this project includes:

- **LibraryItem base class:** Implemented the abstract parent class shared by library items, including common item details, availability and borrowing information, getters, and the borrow/return state operations.
- **Book class:** Implemented the Book class as a derived class, including author information, item display, and file serialization.
- **ItemUnavailableException:** Implemented the exception used when an unavailable item is borrowed.
- **Ebook extension:** Added the Ebook class with author, file-format, and file-size details, including display and serialization support.
- **Validation and reliability:** Added validation for item IDs, titles, Book/Ebook metadata, and Ebook file sizes; strengthened account-file validation and restricted administrator creation to the initial admin.
- **Testing and CI:** Added Book, Ebook, validation, and authentication tests, plus a GitHub Actions workflow to build the application and run the tests automatically.
- **Documentation:** Updated the project instructions and documented the current password-storage limitation.

These are my contributions to the group project; other project features were developed collaboratively by the team.

## Features

- Admin and member accounts
- Book, Magazine and Ebook item types
- Borrowing and returning with a 14-day loan period
- Duplicate ID checks and library capacity limits
- Persistent item and account data
- Member return statistics and Good Reader status

## Requirements

- C++17-compatible compiler (GCC or Clang)

## Build

From the repository root:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude main.cpp src/*.cpp -o library_system
```

## First-time setup

Create the initial administrator account:

```bash
./library_system --create-admin
```

Only the first administrator account can be registered. After setup, start the application normally:

```bash
./library_system
```

The application creates its `data/` directory automatically. Account records are stored in `data/users.txt`; library items are stored in `data/items.txt`.

## Tests

The standalone tests can be built and run from the repository root:

```bash
g++ -std=c++17 -Iinclude tests/test_book.cpp src/Book.cpp src/LibraryItem.cpp -o test_book && ./test_book
g++ -std=c++17 -Iinclude tests/test_ebook.cpp src/Ebook.cpp src/LibraryItem.cpp -o test_ebook && ./test_ebook
g++ -std=c++17 -Iinclude tests/test_validation.cpp src/Book.cpp src/Ebook.cpp src/LibraryItem.cpp -o test_validation && ./test_validation
g++ -std=c++17 -Iinclude tests/test_authentication.cpp src/*.cpp -o test_authentication && ./test_authentication
```

GitHub Actions runs the application build and these tests on pushes and pull requests.

## Security note

This is an educational command-line project, not production authentication software. Account passwords are currently stored as plain text in the local account file. Do not reuse real passwords or deploy this application with real user accounts. A production version must use a vetted password-hashing library (such as Argon2id or bcrypt) with per-account salts and an appropriate migration strategy.
