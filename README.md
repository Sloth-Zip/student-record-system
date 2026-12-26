# Student Record System

![banner](banner.svg)

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)

A console program in C++ to manage student records.

## Features
- Add, list, search, update and delete students
- Show the topper (or toppers, if marks are tied)
- Checks input and rejects duplicate roll numbers
- Saves records to `students.txt`, so they stay after you close the program

## Run it
```
g++ -std=c++17 main.cpp -o students
./students
```

## Example output
Listing three students, then asking for the topper:

```
Roll    Marks   Name
101     88      Aisha
102     92      Rohan
103     79      Meera

102     92      Rohan
```

## Concepts used
Structs, `std::map`, functions, file handling and input validation.
