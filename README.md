# Bank Management System (C++)

A console bank system built with object-oriented C++: clients, transactions, and system users with permissions. All data is stored in text files.

## Features

**Clients**
- List, add, update, delete, and find clients
- Deposit, withdraw, and transfer between accounts
- Total balances report

**Users & security**
- Login screen; the account is locked after 3 failed attempts
- Manage system users (add, update, delete, find, list)
- Per-user permissions stored as a bitmask (`enPermissions`), checked before each menu option opens
- Login register: every login is logged with date, time, and user

## Design

| Folder | Role |
|---|---|
| `models/` | `clsPerson` → `clsBankClient`, `clsUser`: data, file loading/saving, and business operations |
| `screens/` | One class per screen, all inheriting from `clsScreen` (shared header) |
| `lib/` | Reusable helpers: `clsString`, `clsDate`, `clsInputValidate`, `clsUtil` |
| `Global.h` | The currently logged-in user |

- Inheritance: `clsBankClient` and `clsUser` both extend `clsPerson`.
- Separation: models never print; screens handle all input and output.
- Records are saved as one line per object with a `#//#` separator.

## Build & Run

Written for Windows (uses `system("cls")` to clear the screen).

```bash
g++ -std=c++17 -o bank main.cpp
./bank
```

Demo login: user `admin`, password `1234` (full permissions, from `Users.txt`).

## Data files

| File | Content |
|---|---|
| `Users.txt` | System users and their permissions |
| `Clients.txt` | Bank clients (created on first save) |
| `RegisterLogin.txt` | Login history (created on first login) |

## Limitations

- Passwords are stored as plain text.
- Single user at a time; no database.

A newer version with stricter business rules (fees, daily limits, ATM cash): [simple-bank-atm](https://github.com/aabdelrahmaanmoo/simple-bank-atm).
