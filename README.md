# C Programming Projects

A collection of 6 console-based applications built in C, organized by difficulty level. This repository tracks my progression from basic control flow and modular functions to dynamic memory management, pointers, recursion, and binary/text file handling.

## Repository Structure

```text
c-projects/
├── easy-projects/
│   ├── Menu-Driven_Scientific_Calculator_and_Unit_Converter.c
│   └── Turn-Based_Tic-Tac-Toe.c
├── medium-projects/
│   ├── Caesar_or_XOR_Text_File_Encryptor_and_Decryptor.c
│   └── File-Backed_Expense_and_Budget_Tracker.c
└── hard-projects/
    ├── Dynamic_Contact_and_Student_Database.c
    └── Dynamic_Matrix_Calculator.c
```

## Projects Overview

### Easy Projects
* **Menu-Driven Scientific Calculator & Unit Converter**
  * Features basic arithmetic, modulus, power/square root functions (`math.h`), temperature conversion (C ↔ F), currency conversion (INR ↔ USD), and area/volume calculations.
  * *Concepts used:* Switch cases, modular functions, input validation.
* **Turn-Based Tic-Tac-Toe**
  * A two-player terminal game with win/draw detection and invalid move handling.
  * *Concepts used:* 2D arrays, loops, conditional game logic.

### Medium Projects
* **Caesar & XOR File Encryptor/Decryptor**
  * Encrypts and decrypts text/binary files using Caesar cipher shifts or bitwise XOR keys, backs up files, and generates character/word/line frequency analytics.
  * *Concepts used:* File I/O (`fgetc`/`fputc`), bitwise operators, ASCII manipulation, frequency arrays.
* **File-Backed Expense & Budget Tracker**
  * Tracks daily expenses with categories, amounts, and notes, saving data persistently to a CSV file (`expenses.csv`). Supports category summaries and searching by date.
  * *Concepts used:* Structs, CSV parsing, string manipulation, file persistence.

### Hard Projects
* **Dynamic Contact & Student Database**
  * Full CRUD (Create, Read, Update, Delete) record manager that dynamically resizes memory as records are added or removed and persists data in a binary file (`database.bin`). Includes sorting by ID, Name, or Score.
  * *Concepts used:* Dynamic memory allocation (`malloc`, `realloc`, `free`), binary file I/O (`fread`/`fwrite`), pointers, sorting algorithms.
* **Dynamic Matrix Calculator**
  * Performs matrix addition, subtraction, multiplication, transpose, and recursive determinant calculation using cofactor expansion. Supports saving and loading matrices from text files.
  * *Concepts used:* Double pointers (`int **`), dynamic 2D array allocation, recursion, memory cleanup, file I/O.

## Author
**Simran**
