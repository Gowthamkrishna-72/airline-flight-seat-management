# Contributing Guidelines

Thank you for your interest in contributing to the **Airline Flight & Seat Management System**!

## Development Setup

1. Clone the repository and ensure you have a C++11-compatible compiler (`g++`, `clang++`, or MSVC) and optionally `cmake` or `make`.
2. Build and run the test suite:
   - **Windows**: `build.bat`
   - **Linux/macOS**: `./build.sh` or `make test`

## Code Standards

- Compile with strict warnings enabled: `-std=c++11 -Wall -Wextra -Werror`.
- Keep business logic decoupled from `stdin`/`stdout` so new features remain unit-testable in `tests/test_main.cpp`.
- Never use unbounded `scanf("%s", ...)` or `system()` shell calls.
- Validate all user inputs and file paths.

## Pull Request Process

1. Create a feature branch from `main` (e.g., `feat/add-passenger-manifest`).
2. Add or update unit tests in `tests/test_main.cpp`.
3. Ensure `build.bat` / `./build.sh` passes with zero warnings.
4. Submit a Pull Request with a clear summary of changes.
