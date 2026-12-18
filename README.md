# C++ Structured Programming Fundamentals

A structured collection of problem-oriented C++ programs covering procedural programming, control flow, memory references, arrays, recursion, and raw file I/O.

This repository follows an independent study track aligned with the California Community Colleges computer science curriculum (**C-ID COMP 112 / CIS 118 — Introduction to Computer Science**).

## Repository Structure

| Folder | Core Topics | Problem-Oriented Exercises |
| :--- | :--- | :--- |
| `01-variables-and-io` | Standard I/O (`cin`/`cout`), data types, constants, `<iomanip>`, `<cmath>` | ATM greedy cash dispenser, CA sales tax & tip bill splitter, logarithmic credit card payoff estimator |
| `02-conditionals-and-loops` | `if/else`, logical operators (`&&`, `||`), `while`, state machines | API Gateway fixed-window rate limiter, FinTech order book circuit breaker *(network packet validator in progress)* |
| `03-functions-and-recursion` | Modular functions, pass-by-value, pass-by-reference, recursion | BMI calculator, tiered electricity bill, reference discount applier, recursive palindrome & power calculators |
| `04-arrays` | 1D arrays, traversal, searching, in-place sorting | Daily sales summary, attendance tracker, in-place score ranking |
| `05-file-io` | Reading, writing, and overwriting `.txt` files (`<fstream>`) | Expense logger and reader, attendance report exporter |

## Tech Stack & Environment
* **Language:** C++ (C++17)
* **Compiler:** Apple Clang (`g++`)
* **Editor:** Visual Studio Code on macOS

## How to Compile & Run
Compile any program from the repository root using `g++`:
```bash
g++ -std=c++17 01-variables-and-io/atm_cash_dispenser.cpp -o atm_dispenser
./atm_dispenser
```
