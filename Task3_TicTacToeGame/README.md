# Task 3: Tic-Tac-Toe Game

Solution for **Task 3** of the CodSoft C++ Programming Internship.

## Problem Statement

Build a simple console-based Tic-Tac-Toe game that allows two players to play against each other on a 3x3 grid.

## Features

- Displays a 3x3 grid with numbered cells (`1`–`9`) for clear move selection.
- Alternates turns between Player `X` and Player `O`.
- Validates input safely against non-numeric entries, out-of-range numbers, and occupied cells.
- Detects wins across rows, columns, and diagonals, as well as draws and ongoing game status.
- Supports replaying multiple matches in a single session.

## Build & Run

### Using g++ (MinGW / GCC)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o tic_tac_toe
./tic_tac_toe
```

> **Windows PowerShell (MSYS2 UCRT64):** Ensure `C:\msys64\ucrt64\bin` is in `PATH` before running `g++`:
> ```powershell
> $env:Path = "C:\msys64\ucrt64\bin;$env:Path"
> g++ -std=c++17 -Wall -Wextra -pedantic -static main.cpp -o tic_tac_toe.exe
> .\tic_tac_toe.exe
> ```

### Using clang++
```bash
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o tic_tac_toe
./tic_tac_toe
```

### Using MSVC (`cl`) in Developer Command Prompt
```powershell
cl /EHsc /W4 /std:c++17 main.cpp
.\main.exe
```
