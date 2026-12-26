# University Management System

[![build](https://github.com/Mubeen220/University-Management-System/actions/workflows/build.yml/badge.svg)](https://github.com/Mubeen220/University-Management-System/actions/workflows/build.yml)

A C++17 console application that combines a marks portal, a cafe ordering system and two small games. It has no external dependencies.

![Demo: viewing marks, ordering at the cafe and playing Tic-Tac-Toe](media/demo.gif)

## Features

| Module | What it does |
|---|---|
| **AU Portal** | Teacher login, then enter and view marks for sections A to D. Marks are stored in CSV files, with totals and a class average. |
| **Cafe** | Four menus, quantities and an itemised bill. |
| **Game Center** | Two-player Tic-Tac-Toe, and a number guessing game (1 to 100, five guesses). |

## Build and run

You need CMake 3.14 or later and a C++17 compiler.

```
cmake -B build
cmake --build build --config Release
```

Run it from the repository folder so that it finds `data/`:

```
./build/university                  # Linux, macOS, MinGW
.\build\Release\university.exe      # Visual Studio
```

The demo login is `teacher` / `demo`. To change it, set the environment variables `AU_PORTAL_USER` and `AU_PORTAL_PASSWORD`. To use another data folder, pass its path as the first argument.

Run the tests with `ctest --test-dir build -C Release`.

## How marks are calculated

| Lab average (14 labs) | Midterm | Final | Project | Total |
|:---:|:---:|:---:|:---:|:---:|
| 15 | 15 | 50 | 20 | **100** |

The students in `data/` are fictional and their marks are randomly generated.

## Code structure

```
src/
  main.cpp        main menu
  portal.*        login, entering and viewing marks
  gradebook.*     student records, CSV loading and saving
  cafe.*          menus and billing
  games.*         Tic-Tac-Toe and number guessing
  input.*         validated keyboard input
tests/tests.cpp   automated tests
data/             sample marks, one CSV file per section
```

Every module reads from and writes to standard C++ streams, so the tests run complete menu sessions without a keyboard.

## From 2022 to now

This began as a single 1,606-line file, a university programming project from 2022, and was refactored in 2026. The [original version](https://github.com/Mubeen220/University-Management-System/blob/1830a66/PROJECT.cpp) is still in the history. The main fixes were:

- **Entered marks can now be viewed.** They used to be saved to files that the viewer never opened.
- **No invented marks.** Several lab, final and project marks were filled with random numbers.
- **One implementation for all sections**, instead of four copies of the same code.
- **Correct cafe bills.** An invalid choice could add an undefined amount.
- **A fair guessing game.** It asked for 1 to 100 but only picked numbers from 1 to 10.
- **Safe input.** Typing letters where a number was expected could send the program into an endless loop.

## Limitations

- The login is a demonstration, not real security: marks are stored as plain text and the password is visible while typing.
- It is designed for one user at a time.

## Credits

Muhammad Mubeen Rubbani, with Abdullah, Salahuddin and Husnain (original 2022 project).
