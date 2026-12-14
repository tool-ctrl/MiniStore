# MiniStore

A C++17 console-based store management system designed to practice object-oriented programming, STL, file I/O, and C++ project development.

## Features

- Product Management
- Inventory Management
- Order Creation and Cancellation
- Product and Order Data Persistence

## Tech Stack

- **Language:** C++17
- **Standard Library:** STL
- **Build System:** CMake
- **IDE:** Visual Studio
- **Version Control:** Git

## Project Structure

```text
MiniStore/
├── CMakeLists.txt
├── README.md
├── main.cpp
├── Product.h
├── Product.cpp
├── ProductManager.h
├── ProductManager.cpp
├── ProductStorage.h
├── ProductStorage.cpp
├── Order.h
├── Order.cpp
├── OrderManager.h
├── OrderManager.cpp
├── OrderStorage.h
└── OrderStorage.cpp
```

## Requirements

- Windows 11
- Visual Studio with C++ development tools
- CMake
- C++17 compatible compiler

## Build Instructions

Configure the project:

```bash
cmake -S . -B build
```

Build the Debug version:

```bash
cmake --build build --config Debug
```

Build the Release version:

```bash
cmake --build build --config Release
```

## Learning Objectives

This project is developed to practice:

- Object-Oriented Programming
- STL Containers and Algorithms
- File I/O
- Class Design and Responsibility Separation
- CMake Project Configuration
- Git Version Control

## Future Improvements

- Add unit tests with GoogleTest
- Improve error handling
- Refactor project architecture
- Develop a backend version using the Drogon framework

## Project Status

This project is under active development.