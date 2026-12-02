# Task 1: Number Guessing Game

Solution for **Task 1** of the CodSoft C++ Programming Internship.

## Problem Statement

Create a program that generates a random number and asks the user to guess it. Provide feedback on whether the guess is too high or too low until the user guesses the correct number.

## Features

- Generates a random number between `1` and `100` using `<random>` (`std::random_device` and `std::mt19937`).
- Guides the user with **Too high!** / **Too low!** feedback until the correct number is guessed.
- Validates non-numeric and out-of-range input safely.
- Tracks total attempts and supports replaying multiple rounds.

## Build & Run

### Using g++ (MinGW / GCC)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o number_guessing_game
./number_guessing_game
```

> **Windows PowerShell (MSYS2 UCRT64):** Ensure `C:\msys64\ucrt64\bin` is in `PATH` before running `g++` (otherwise `g++` cannot locate its internal compiler DLLs):
> ```powershell
> $env:Path = "C:\msys64\ucrt64\bin;$env:Path"
> g++ -std=c++17 -Wall -Wextra -pedantic -static main.cpp -o number_guessing_game.exe
> .\number_guessing_game.exe
> ```

### Using clang++
```bash
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o number_guessing_game
./number_guessing_game
```

### Using MSVC (`cl`) in Developer Command Prompt
```powershell
cl /EHsc /W4 /std:c++17 main.cpp
.\main.exe
```
