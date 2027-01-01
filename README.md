# Address Book Management System Using C

A menu-driven Address Book application developed in C to manage contact information. The project demonstrates modular programming, structures, pointers, input validation, and file handling.

## Features

- Add new contacts.
- Search for existing contacts.
- Edit contact information.
- Delete contacts.
- Display the list of saved contacts.
- Save contact information to a file.
- Validate user inputs to maintain accurate contact records.

## Technologies and Concepts

- **Programming Language:** C
- **Data Management:** Structures
- **File Handling:** File operations for storing contact information
- **C Concepts:** Structures, pointers, functions, header files, string handling
- **Programming Approach:** Modular programming
- **Operations:** CRUD (Create, Read, Update, Delete)

## Project Structure

```text
AddressBook/
│
├── main.c
├── contact.c
├── contact.h
├── file.c
├── file.h
├── contacts.txt
└── README.md
```

## Compilation

Compile the source files using GCC:

```bash
gcc main.c contact.c file.c -o address_book
```

## Execution

**Linux:**

```bash
./address_book
```

**Windows:**

```bash
address_book.exe
```

Follow the application menu to add, search, edit, delete, and display contacts.

## Data Storage

Contact information is stored in `contacts.txt` using file handling operations.

This allows saved contact records to be accessed in future program executions.

## Learning Outcomes

- Understanding structures and pointers in C.
- Implementing CRUD operations.
- Performing input validation.
- Working with file handling for persistent data storage.
- Developing modular applications using multiple source and header files.
- Understanding how to organize and maintain a multi-file C project.

## Author

**Chidananda Salmani**

B.E. in Electrical and Electronics Engineering  
Government Engineering College, Talakal  
Visvesvaraya Technological University (VTU)  
Graduation Year: 2026