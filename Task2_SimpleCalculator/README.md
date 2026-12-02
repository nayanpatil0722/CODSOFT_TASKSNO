# Task 2: Simple Calculator

Solution for **Task 2** of the CodSoft C++ Programming Internship.

## Problem Statement

Develop a calculator program that performs basic arithmetic operations such as addition, subtraction, multiplication, and division. Allow the user to input two numbers and choose an operation to perform.

## Features

- Supports **Addition (`+`)**, **Subtraction (`-`)**, **Multiplication (`*`)**, and **Division (`/`)**.
- Accepts operation selection by either arithmetic symbol (`+`, `-`, `*`, `/`) or menu number (`1`-`4`).
- Validates non-numeric input, trailing characters, and invalid operation choices safely.
- Prevents division by zero with a clear error message.
- Allows performing multiple calculations in a single session.

## Build & Run

### Using g++ (MinGW / GCC)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o simple_calculator
./simple_calculator
```

> **Windows PowerShell (MSYS2 UCRT64):** Ensure `C:\msys64\ucrt64\bin` is in `PATH` before running `g++`:
> ```powershell
> $env:Path = "C:\msys64\ucrt64\bin;$env:Path"
> g++ -std=c++17 -Wall -Wextra -pedantic -static main.cpp -o simple_calculator.exe
> .\simple_calculator.exe
> ```

### Using clang++
```bash
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o simple_calculator
./simple_calculator
```

### Using MSVC (`cl`) in Developer Command Prompt
```powershell
cl /EHsc /W4 /std:c++17 main.cpp
.\main.exe
```
