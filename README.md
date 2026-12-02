# Library Borrowing System

**Object-Oriented Programming II — Group 5**  
Dong-Eui University | 2026

## Project Overview

The Library Borrowing System is a console-based C++ application developed using object-oriented programming principles. Administrators manage library inventory, while members register, log in, borrow and return items, and track their Good Reader status. The system supports books, magazines and ebooks and uses local text files to preserve data between sessions.

## Features

| Administrator | Member |
| --- | --- |
| Add books, magazines and ebooks | Register and log in |
| Remove available items | View available items by category |
| View all items grouped by category | Borrow and return items |
| Prevent removal of borrowed items | View return statistics and Good Reader status |

The system also provides role-based menus, duplicate ID and username checks, a 14-day borrowing period, input validation, custom exceptions and file persistence.

## OOP Concepts

| Concept | Implementation |
| --- | --- |
| Encapsulation | Private attributes, getters and controlled member functions |
| Abstraction | Abstract `User` and `LibraryItem` classes |
| Inheritance | `Admin` and `Member` derive from `User`; `Book`, `Magazine` and `Ebook` derive from `LibraryItem` |
| Runtime polymorphism | Virtual menus, item display and serialization |
| Composition | `Library` owns its item and user objects |
| Templates | Generic numeric input validation in `MenuInput` |
| Constructor overloading | New and restored member accounts |
| Exception handling | Custom exceptions for library and file operations |
| Memory management | Dynamic objects, virtual destructors and smart pointers |
| File handling | Reading and writing user and item records |

## UML Class Diagram

The final color-coded UML diagram documents class attributes, methods, inheritance, composition and dependencies. It is prepared separately for the final presentation.

## Project Structure

```text
Library-Borrowing-System/
├── include/              # Class declarations and MenuInput
├── src/                  # Class implementations
├── tests/                # Individual class and regression tests
├── scripts/
│   └── seed_demo.sh       # Demonstration data generator
├── main.cpp              # Program entry point and session integration
├── .gitignore
└── README.md
```

The build commands create `build/`. The application creates `data/` in its current working directory when needed.

## Requirements

- A modern C++17 compiler with standard library support for `std::filesystem` (GCC or Clang).
- Git for cloning the repository.
- Terminal on macOS/Linux or Git Bash on Windows with a modern MinGW-w64 compiler on PATH.

No external libraries or database server are required.

## Build and Run

Clone the repository:

```bash
git clone https://github.com/AnoujPandey/Library-Borrowing-System.git
cd Library-Borrowing-System
```

### macOS and Linux

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude main.cpp src/*.cpp -o build/library_system
./build/library_system
```

### Windows (Git Bash)

```bash
g++ --version
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude main.cpp src/*.cpp -o build/library_system.exe
./build/library_system.exe
```

Use a recent compiler; older versions such as GCC 6.3 do not provide the required C++17 filesystem support.

### Create an Administrator

Administrator registration is a separate local setup operation. From the project root, run:

```bash
./build/library_system --create-admin
```

On Windows, use `./build/library_system.exe --create-admin`.

Enter a unique positive ID, full name, username and password. Members register through the main menu. A second administrator setup is rejected before prompting. Run the application from the same working directory used to create the administrator.

## Demonstration Data

After building, generate an isolated demonstration dataset from the project root:

```bash
sh scripts/seed_demo.sh
```

The script creates five demo accounts and 18 items (six books, six magazines and six ebooks) in `build/demo/data/`. Thirteen items are available and five are borrowed, including two overdue loans. It requires a new demonstration directory and does not overwrite existing demo data or the normal application's `data/`. To create another dataset, use `sh scripts/seed_demo.sh build/demo2`.

Run the demo from its own working directory:

```bash
(cd build/demo && ../library_system)
```

On Windows (Git Bash):

```bash
(cd build/demo && ../library_system.exe)
```

| Role | User ID | Username | Password |
| --- | ---: | --- | --- |
| Administrator | 1 | admin | admin123 |
| Member | 101 | member | member123 |
| Regular reader | 102 | reader | reader123 |
| Test student | 103 | student | student123 |
| Experienced reader | 104 | experienced | experienced123 |

These credentials are for local demonstration only. IDs 11–20 are reserved for live additions.

| Item ID | Borrower | Initial state |
| ---: | --- | --- |
| 4 | reader | Due in 14 days; return to reach Good Reader status |
| 21 | member | Due in 7 days |
| 24 | member | Due in 10 days |
| 7 | student | Overdue by 3 days |
| 26 | student | Overdue by 5 days |

The `experienced` account starts with two on-time returns and one overdue return. The script also generates `data/inventory_dates.csv` (sample acquisition dates) and `data/loan_history.csv` (seven historical returns and five active loans, with UTC calendar dates). These CSV files are **reference-only snapshots** of the generated sample data. The application does not read or update them; live borrowing and returning use `items.txt` and the counters in `users.txt`. Due days in the application's records are UTC days since the Unix epoch.

### Suggested Demonstration

1. Log in as the administrator, view grouped inventory, add an item with a new ID and log out.
2. Log in as `member`, borrow an available item, log out and log in again to verify persistence. Return the item.
3. Log in as `reader` and return item 4 before its deadline to demonstrate Good Reader status.
4. Log in as `student` and return overdue item 7 to demonstrate overdue statistics.

Use fresh demo data for a repeatable demonstration.

## Good Reader System

A member qualifies as a Good Reader after at least five on-time returns and zero overdue returns. Every successful return updates the member's statistics. The demo `reader` account starts with four on-time returns and no overdue returns.

## Data Persistence

| File | Purpose | Managed by |
| --- | --- | --- |
| `data/users.txt` | User accounts and member return statistics | `AuthenticationSystem` |
| `data/items.txt` | Inventory, item types, availability, borrower IDs and due dates | `FileManager` |

Records use pipe-separated fields. Data paths are relative to the working directory. Items are restored at login and saved when the session ends; changed member return statistics are saved separately.

## Exception Handling

| Exception | Purpose |
| --- | --- |
| `LibraryException` | General library operation errors |
| `LibraryFullException` | Library capacity exceeded |
| `ItemNotFoundException` | Requested item does not exist |
| `ItemUnavailableException` | Requested item is already borrowed |
| `FileIOException` | File reading, writing or record validation errors |

## Testing

Compile and run the tests individually from the project root using Terminal or Git Bash:

```bash
(
    set -e
    mkdir -p build
    for file in tests/test_*.cpp
    do
        name=$(basename "$file" .cpp)
        g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude "$file" src/*.cpp -o "build/$name"
        "./build/$name"
    done
)
```

On Windows, append `.exe` to both output paths in the loop. Each test has its own entry point, so do not compile `main.cpp` with the tests.

The tests cover user classes, authentication, library operations, item classes, file persistence, input validation and exceptions.

## Team Members and Responsibilities

| Member | Primary implementation |
| --- | --- |
| Anish | LibraryItem, Book, Ebook, ItemUnavailableException |
| Anouj | User, Member, Admin, AuthenticationSystem, ItemNotFoundException, MenuInput |
| Topendra | Library, LibraryException, LibraryFullException |
| Kabiraj | Magazine, FileManager, FileIOException |
| All members | main.cpp |

[GitHub contribution history](https://github.com/AnoujPandey/Library-Borrowing-System/graphs/contributors)

## Project Limitations

- The library inventory has a capacity of 100 items.
- Data is stored locally in text files, and passwords are stored in plain text for this classroom implementation. Do not use real passwords or commit local account data.
- Item data and member statistics are saved separately, not as one atomic transaction.
- The application is intended for a single local process, not concurrent or production use.

---

**Developed by Group 5 — Object-Oriented Programming II, Dong-Eui University.**
