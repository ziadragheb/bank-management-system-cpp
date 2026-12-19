# Bank Management System (C++)

A console banking application written in C++ with object-oriented design. It was built from scratch as the final project of the Abu Hadhoud programming track (course 11, Bank System). There is no starter code; the only dependency is the C++ standard library.

## What the program does

- **Client management**: list all clients, add a new client, delete a client, update client information, and find a client by account number. A client record holds first name, last name, email, phone, account number, PIN and balance.
- **Transactions**: deposit to an account, withdraw from an account, and transfer money between two accounts. Each transfer is appended to a transfer log with the date and time, source and destination account numbers, amount, the balance left on both accounts and the user who made it. The transfer log has its own screen.
- **Users and permissions**: the staff who operate the system are separate user accounts, each with a bitmask of permissions (list clients, add client, delete client, update clients, find client, transactions, manage users, show login register). Every screen checks the current user's permission before it opens and prints "Access Denied" when the permission is missing.
- **Login and login register**: the program starts on a login screen. Every login attempt is written to the login register file with date and time, user name, password and permissions, and the "Show Login Register" screen reads that file back as an audit trail.
- **Currency exchange**: a currency table (country, code, name, rate against the dollar), a screen to list currencies, find a currency by code, update a rate, and a calculator that converts an amount between two currencies.
- **Screen layer**: every screen is a class derived from a shared `clsScreen` base class, which draws the screen header (title, current user, date) and holds the access-right check. Each screen exposes a static `Show...Screen()` method, and the menu screens call them.
- **File-based persistence**: data lives in plain text files next to the program, loaded on start and rewritten on every change. Records use `#//#` as the field separator.

## Project layout

| File | Role |
| --- | --- |
| `main.cpp` | Entry point. Runs the login loop, then the main menu. |
| `clsScreen.h` | Base class for all screens: header drawing and permission check. |
| `clsPerson.h` | Person data shared by clients and users. |
| `clsBankClient.h` | Client records, client operations (deposit, withdraw, transfer) and the transfer log. |
| `clsUser.h` | User records, the permission enum and the login register. |
| `clsMainScreen.h`, `clsLoginScreen.h`, `clsTransactionsScreen.h`, `clsManageUsers.h`, `clsCurrencyExchangeMainScreen.h` | Menu screens. |
| `cls*Screen.h` | One header per screen (add, delete, update, find, list, deposit, withdraw, transfer, transfer log, register, currency screens). |
| `clsString.h`, `clsDate.h`, `clsUtil.h`, `clsInputValidate.h` | Helpers for string splitting and trimming, dates, encryption and validated input. |

## Data files

The program reads and writes four text files in its working directory:

- `Clients.txt`: client records.
- `Users.txt`: system users, their encrypted password and their permissions.
- `Currencies.txt`: the currency table with exchange rates.
- `LoginRegister.txt`: the login audit trail.

All four are seeded with sample data so the program runs straight away.

## Build and run

1. Open `BankManagementSystem.sln` in Visual Studio 2022 (toolset v143, Windows desktop development with C++).
2. Select the `x64` configuration and build the solution.
3. Run it with F5, or run the produced `BankManagementSystem.exe` from a folder that contains the four `.txt` files.

Log in with one of the demo users in `Users.txt`. `User1` has full permissions and the PIN `1234`.

## Notes

- The project was written while learning, so some parts are intentionally simple. Passwords, for example, are stored with a basic character-shift cipher rather than a hash.
- The demo clients and users in the data files are sample data, not real people.
