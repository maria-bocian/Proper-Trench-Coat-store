# Trench Coat Shop

A trench coat shop management application built with **C++** and **Qt**, developed as a university OOP project.

## Features

### Admin Mode
- Add, remove, and update trench coats
- View all coats in a table display
- Input validation for size, price, quantity, and photo link

### User Mode
- Browse available trench coats one by one
- Filter coats by size (S, M, L, XL)
- Add coats to a shopping basket
- Export shopping basket as **CSV** or **HTML**

## Architecture

The project follows a **layered architecture**:

- **UI Layer** - Qt-based graphical interface (`AdminUI`, `UserUI`)
- **Service Layer** - Business logic (`AdminService`, `UserService`)
- **Repository Layer** - Data access and file persistence (`CoatRepo`)
- **Domain Layer** - Core entity (`TrenchCoat`)

### OOP Concepts Used
- Inheritance and polymorphism (file writers: `FileWriter` -> `CSVFileWriter`, `HTMLFileWriter`)
- Custom exceptions (`RepositoryException`, `ValidationException`, `InputException`)
- Operator overloading (`<<`, `>>`, `==`)
- Encapsulation with getters/setters

## Build

Built with **Visual Studio 2022** and **Qt** (Qt VS Tools extension).

1. Open `a8-9.sln` in Visual Studio
2. Make sure Qt VS Tools is installed and configured
3. Build and run (x64 Debug)

## Data

Coats are stored in `coats.txt` using comma-separated values:
```
size,colour,price,quantity,photograph_link
```
