# Library Management System (C++)

Console-based library management program built in C++ for the Object-Oriented Programming course (`01418113`).

## Features
- Manage physical books (`Book`) and e-books (`EBook`) using inheritance and polymorphism (`LibraryItem`)
- Search items by ID, title, or author
- Borrow and return items with automatic late-fee calculation
- Save and load records from `library_data.txt`

## Run
```bash
g++ -std=c++17 main.cpp -o main
./main
```
