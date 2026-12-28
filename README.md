# C++ Fundamentals

A collection of console-based C++ projects built to practice procedural programming, structured data design, input validation, and modular problem-solving.

## Projects

| # | Project | Description | Key Concepts |
|---|---------|-------------|--------------|
| 01 | [Rock-Paper-Scissors](./01-rock-paper-scissors) | Multi-round CLI game (1–10 rounds) against a randomized computer opponent with per-round and final match summaries. | `enum`, `struct`, modular functions, `switch` statements, input validation, `rand()`/`srand()` |
| 02 | [Math Quiz](./02-math-quiz) | Customizable arithmetic quiz supporting 1–100 questions across Easy, Medium, Hard, and Mixed difficulties and operations (`+`, `-`, `*`, `/`). | Nested `struct`s, fixed-size arrays, pass-by-reference, dynamic question generation, pass/fail evaluation |

## Build & Run

> **Platform Note:** These projects use Windows-specific console commands (`system("cls")` and `system("color ...")`) for screen clearing and color feedback, so they are intended to be compiled and run on Windows.

Using `g++` (MinGW):
```bash
g++ 01-rock-paper-scissors/main.cpp -o rps.exe
./rps.exe
