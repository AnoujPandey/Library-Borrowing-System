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

Selecting **Borrow an Item** displays only available inventory before asking for an item ID. Selecting **Return an Item** displays only the logged-in member's active loans, including overdue items. If no eligible items exist, the application displays a message and returns to the member menu without requesting an ID.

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

The final color-coded UML diagram documents class attributes, methods, inheritance, composition and dependencies. It is prepared separately for the final presentation. The latest authentication improvement adds `hasAdmin() const` to `AuthenticationSystem`; the member menu improvements do not change class declarations or relationships.

## Project Structure

```text
Library-Borrowing-System/
├── include/              # Class declarations and MenuInput
├── src/                  # Class implementations
├── tests/                # Individual class and regression tests
├── data/
│   ├── users.txt         # Synthetic accounts and return counters
│   ├── items.txt         # Sample inventory and active loans
│   ├── inventory_dates.csv # Acquisition-date reference snapshot
│   └── loan_history.csv   # Loan-history reference snapshot
├── build/                # Generated locally; not tracked
├── main.cpp              # Program entry point and session integration
├── .github/workflows/    # Automated C++ build and regression checks
├── .gitignore
└── README.md
```

The build commands create `build/`. The repository includes ready-to-use synthetic sample data in `data/`. Run from the project root; no seed script or separate working directory is required.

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

The bundled data already includes an administrator. For an empty account store only, administrator registration is a separate local setup operation. From the project root, run:

```bash
./build/library_system --create-admin
```

On Windows, use `./build/library_system.exe --create-admin`.

Enter a unique positive ID, full name, username and password. Members register through the main menu. A second administrator setup is rejected before prompting:

```text
Error: An administrator account already exists.
Only one administrator account is allowed.
Please log in using your existing administrator credentials.
```

With the bundled sample data, simply log in with the existing demo administrator. No separate seed command is needed.

## Demonstration Data

A fresh clone contains five synthetic demo accounts and 18 items (six books, six magazines and six ebooks). Initially 13 items are available and five are borrowed, including two overdue loans as of December 2, 2026. Compile and run normally from the project root.

| Role | User ID | Username | Password |
| --- | ---: | --- | --- |
| Administrator | 1 | admin | admin123 |
| Member | 101 | member | member123 |
| Regular reader | 102 | reader | reader123 |
| Test student | 103 | student | student123 |
| Experienced reader | 105 | experienced | experienced123 |

These credentials are public, synthetic classroom examples only. IDs 11–20 and member ID 104 are reserved for live additions. Never put real credentials or personal records in these files or commit changes to live application data.

| Item ID | Borrower | Initial state |
| ---: | --- | --- |
| 4 | reader | Due 2026-12-16; return by this date to reach Good Reader status |
| 21 | member | Due 2026-12-09 |
| 24 | member | Due 2026-12-12 |
| 7 | student | Due 2026-11-29 |
| 26 | student | Due 2026-11-27 |

The `experienced` account starts with two on-time returns and one overdue return. The bundled data also includes `data/inventory_dates.csv` (sample acquisition dates) and `data/loan_history.csv` (seven historical returns and five active loans, with UTC calendar dates). These CSV files are **reference-only snapshots** of the initial sample data. The application does not read or update them; live borrowing and returning use `items.txt` and the counters in `users.txt`. Due days in the application's records are UTC days since the Unix epoch.

## Final Presentation and Live Demonstration

The 15-minute presentation uses the color-coded UML diagram alongside the running terminal application. Each member explains their own implementation and demonstrates the corresponding functionality. Source code is available for questions.

| Time | Presenter | Focus |
| --- | --- | --- |
| 00:00–03:30 | Anouj | Introduction, authentication, user hierarchy and member menu |
| 03:30–06:30 | Anish | Library item hierarchy, inheritance and item display |
| 06:30–10:00 | Topendra | Library operations, borrowing, exceptions and return statistics |
| 10:00–13:30 | Kabiraj | Magazine class, file handling and persistence |
| 13:30–15:00 | All members | Buffer and questions |

### Before the Presentation

- Use a fresh checkout of the bundled sample data or verify that rehearsal has not changed the demonstration records.
- Compile once using the Build and Run instructions and open the UML diagram beside the terminal.
- Start from the project root with `./build/library_system` (or `./build/library_system.exe` on Windows). No seed script or administrator setup is required.
- The following sequence assumes member ID 104 and item IDs 11, 12 and 13 are unused, and that the reader still has four on-time returns, zero late returns and an active loan for item 4.

### 1. Anouj — User Management and Authentication

1. Introduce the project and explain `User`, `Member`, `Admin`, `AuthenticationSystem`, `MenuInput` and `ItemNotFoundException` using the UML.
2. Enter `abc` at the main menu to demonstrate numeric input validation.
3. Select main menu option 1 and register member ID **104**, full name **Demo Member**, username **demo**, password **demo123**.
4. Select option 2 and log in as the new member. Choose member option 3 (Return an Item). The message `You have not borrowed any items yet.` appears without an item-ID prompt.
5. Choose member option 5 to log out, then log in as `admin` / `admin123`. Explain how the same virtual `showMenu()` call selects the correct role-specific menu at runtime.
6. Leave the Admin menu open for Anish. Explain that the existing administrator is protected by `hasAdmin()` and the signup restriction.

### 2. Anish — Library Item Hierarchy

1. Explain `LibraryItem`, `Book`, `Ebook` and `ItemUnavailableException`.
2. Select Admin option 5 to show the six books, six magazines and six ebooks grouped by category. Explain virtual `displayInfo()` and type-specific attributes.
3. Select Admin option 1 to add Book ID **11**, title **C++ Fundamentals**, author **Demo Author**.
4. Select Admin option 3 to add Ebook ID **12**, title **OOP Guide**, author **Demo Author**, format **PDF**, size **8.5 MB**.
5. Select Admin option 6 to save and log out.

### 3. Topendra — Borrowing, Returning and Good Reader Status

1. Explain `Library`, composition, ownership, loan rules and custom exceptions.
2. Log in as `reader` / `reader123` and select member option 4. The fresh sample account has four on-time returns, zero overdue returns and Good Reader status No.
3. Select member option 2. The available inventory is displayed before the ID prompt. Borrow item **11**.
4. Select option 2 again and deliberately enter item ID 11. The item is absent from the available list, and the attempted repeat borrow is rejected.
5. Select option 3. Only the reader's active loans are displayed. Return item **4** by its due date.
6. Select option 4 again to show five on-time returns, zero overdue returns and Good Reader status Yes; then select option 5 to save and log out.
7. If time permits, log in as `student` / `student123`, choose option 3, return overdue item **7**, inspect option 4 and log out.

The fixed sample dates use December 2, 2026 as the baseline. After December 16, 2026, return the newly borrowed item 11 instead of item 4 to demonstrate an on-time return without recording a late return. The application does not reset saved data on startup.

### 4. Kabiraj — File Handling and Persistence

1. Explain `Magazine`, `FileManager`, `FileIOException` and item serialization.
2. Log in as `admin` / `admin123`; choose Admin option 2 and add Magazine ID **13**, title **Science Today**, issue number **30**.
3. Choose Admin option 6, then main menu option 3 to exit after saving.
4. Restart the application from the project root and log in as admin. Select option 5 to verify that items 11, 12 and 13 remain in the inventory.
5. Explain the two application storage files and the two reference-only CSV snapshots in `data/`. Conclude with the automated testing results and invite questions.

The same sample data supports independent demonstrations: `experienced` has previous return statistics but no active loans, while `member` has active loans for items 21 and 24. These accounts can be used as backup examples.

### Existing local checkout and data protection

Before pulling this update into a checkout with an existing untracked `data/` directory, exit the application and move that directory to a unique backup outside the repository (or inside ignored `build/`). A fresh clone has the bundled sample data immediately; an existing checkout needs this backup step to avoid overwriting local records. Your prior accounts remain in the backup. Do not blindly overwrite or merge account files because user IDs and usernames must remain unique.

The four bundled sample files are tracked by Git. `.gitignore` does not protect tracked files from being committed after they are modified. Use `git status`, stage source files explicitly, and never stage changed `data/` files or use `git add .` after running with personal data. To repeat the original demonstration safely, use a fresh clone or an isolated copy of the original sample files.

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

The 13 unit test programs cover user classes, authentication, library operations, item classes, file persistence, input validation and exceptions. GitHub Actions additionally checks duplicate administrator setup, the bundled dataset, successful borrowing and returning, member-specific loan selection, rejection of another member's return and the no-eligible-items cases. The latest application revision passed these checks: [GitHub Actions run 46798245220](https://github.com/AnoujPandey/Library-Borrowing-System/actions/runs/46798245220). CI operates on temporary copies of the sample data for command-line scenarios.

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
- Data is stored locally in text files, and passwords are stored in plain text for this classroom implementation. The tracked sample files contain only public synthetic credentials. Never commit live account data or real passwords.
- The acquisition and loan-history CSV files are reference-only snapshots, not live audit logs.
- Item data and member statistics are saved separately, not as one atomic transaction.
- The application is intended for a single local process, not concurrent or production use.

---

**Developed by Group 5 — Object-Oriented Programming II, Dong-Eui University.**
