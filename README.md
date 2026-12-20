# Address Book Management System

A menu-driven address book written in C. It lets you manage contacts from the terminal and saves them to a CSV file.

## Features

- Create a new contact
- Search for a contact
- Edit a contact
- Delete a contact
- List all contacts
- Validates name, phone number and email input
- Saves and loads contacts from a CSV file

## Concepts Used

- Structures and arrays
- File handling (CSV)
- Multiple source files with header files
- Input validation

## Project Files

| File | Purpose |
|------|---------|
| `main.c` | Menu and program flow |
| `contact.c` / `contact.h` | Contact operations |
| `file.c` / `file.h` | Saving and loading the CSV file |
| `populate.c` / `populate.h` | Loads sample contacts |
| `contacts.csv` | Stored contact data |

## How to Build and Run

```
gcc main.c contact.c file.c populate.c -o addressbook
./addressbook
```

On Windows, run `addressbook.exe` instead.

## Author

Raghul A, ECE graduate
[LinkedIn](https://www.linkedin.com/in/raghula101)
