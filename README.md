# Airline Flight & Seat Management System

A modular, cross-platform C++11 console application for managing airline flight schedules, searching direct and connecting routes, and handling per-flight Business & Economy class seat reservations with persistent file storage.

---

## 1. Project Overview

The **Airline Flight & Seat Management System** is an interactive terminal application designed to manage flight operations and passenger seat layouts. It loads flight schedules from CSV-formatted text storage (`data/flights.txt`) and per-flight seat maps from structured layout storage (`data/all_flights.txt`), providing real-time CRUD operations, multi-criteria flight search, and visual ANSI-colored seat maps.

---

## 2. Problem Statement

Airline ground staff and reservation operators need a lightweight, reliable, and offline-capable tool to:
- Maintain accurate flight schedules (Flight ID, Origin, Destination, Date, Time, Gate, Status).
- Quickly look up direct and same-day connecting flights, airport arrivals/departures, and flight statuses.
- Visualize and update Business Class (2-aisle-2) and Economy Class (3-aisle-3) seat availability per flight without data corruption.

---

## 3. Project Objectives

- Provide safe, validated flight schedule CRUD operations with persistent storage.
- Support direct and same-day connecting flight discovery with chronological departure validation.
- Offer per-flight interactive seat booking and cancellation with availability tracking.
- Ensure cross-platform compatibility (Windows, Linux, macOS) with zero external runtime dependencies.
- Maintain strict memory safety, bounded input handling, and atomic-style file updates.

---

## 4. Main Features

- **Flight Management**:
  - Add new flights with strict field validation and case-insensitive duplicate ID detection.
  - Update flight date, time, gate, or multi-word status (e.g., `Delayed due to bad weather`).
  - Delete flights with confirmation prompt.
  - Paginated display of all flights (25 per page) with color-coded status indicators.
- **Flight Search**:
  - **Search by Route**: Finds direct flights; if none exist, searches for same-day connecting flights where Leg 2 departs after Leg 1.
  - **Search by Status**: Case-insensitive partial/full status matching.
  - **Search by Airport**: Displays separate **Arrivals** and **Departures** tables for any city.
  - **Search by Date and Airport**: Filters arrivals and departures for a specific date and city.
- **Seat Booking System**:
  - Validates Flight ID against the flight schedule.
  - Displays Business Class (`A1`–`D4`, 16 seats) and Economy Class (`E1`–`T6`, 96 seats) with live availability counts.
  - Books and cancels seats with double-booking prevention and persistent saving.

---

## 5. Additional Features

- Automatic Windows Virtual Terminal Processing (`ENABLE_VIRTUAL_TERMINAL_PROCESSING`) for crisp ANSI colors in Windows CMD/PowerShell.
- `IOP_DATA_DIR` environment variable support for custom data directories and isolated testing.
- Dynamic `std::vector` storage (no hardcoded 350-flight limit).
- Automated unit & integration test suite (`tests/test_main.cpp`).

---

## 6. Technology Stack

- **Language**: C++11 (`g++`, `clang++`, or MSVC)
- **Standard Libraries**: `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<ctype.h>`, `<vector>`, `<windows.h>` (Windows console color init only)
- **Storage**: Flat-file CSV (`flights.txt`) and sectioned text (`all_flights.txt`)
- **Build Tools**: `build.bat` (Windows), `build.sh` (Linux/macOS), `Makefile`, `CMakeLists.txt`
- **CI/CD**: GitHub Actions (`.github/workflows/ci.yml`)

---

## 7. System Requirements

- **OS**: Windows 10/11, Linux, or macOS
- **Compiler**: GCC 6.3+ (MinGW on Windows), Clang 5+, or MSVC (Visual Studio 2017+)
- **Optional**: CMake 3.10+, GNU Make, or Docker

---

## 8. Architecture Overview

The application is structured into decoupled modules:
- `utils`: Cross-platform console initialization, bounded input readers, string helpers, domain validators, and safe data-path resolution.
- `flight`: `FlightDatabase` management, CSV persistence, CRUD operations, and route/status/airport search logic.
- `seats`: `SeatMap` management, exact `#FLIGHT` section parsing, seat booking/cancellation, and layout rendering.
- `main`: Interactive menu loop connecting Flight Management and Seat Booking.

---

## 9. Project Folder Structure

```text
IOP PROJECT/
├── .github/
│   ├── workflows/ci.yml       # Automated Windows & Linux CI build/test
│   └── dependabot.yml         # Weekly GitHub Actions dependency updates
├── data/
│   ├── flights.txt            # Flight schedule database (300 sample flights)
│   └── all_flights.txt        # Per-flight seat layout database
├── legacy/                    # Original academic prototype files (preserved)
├── src/
│   ├── main.cpp               # Application entry point and menus
│   ├── flight.h / flight.cpp  # Flight CRUD, search, and CSV persistence
│   ├── seats.h / seats.cpp    # Seat layout parsing, booking, and display
│   └── utils.h / utils.cpp    # Validation, safe I/O, and console helpers
├── tests/
│   └── test_main.cpp          # Unit and integration test suite
├── .env.example               # Optional environment configuration template
├── .gitignore                 # Excludes build artifacts, binaries, and secrets
├── build.bat                  # Windows build & test script
├── build.sh                   # Linux/macOS build & test script
├── CMakeLists.txt             # CMake build configuration
├── CONTRIBUTING.md            # Contribution guidelines
├── Dockerfile                 # Multi-stage container build
├── Makefile                   # Make build & test targets
├── README.md                  # Project documentation
└── SECURITY.md                # Security policy and implemented protections
```

---

## 10. Screenshots

*Screenshots are not included in this repository. Run the application locally to view the ANSI-colored terminal tables and seat maps.*

---

## 11. Prerequisites

- **Windows**: Install MinGW-w64 or MinGW (`g++` in `PATH`).
- **Linux (Ubuntu/Debian)**: `sudo apt-get update && sudo apt-get install -y g++ make`
- **macOS**: `xcode-select --install`

---

## 12. Installation Instructions

### Windows
```cmd
git clone <repository-url>
cd "IOP PROJECT"
build.bat
```

### Linux / macOS
```bash
git clone <repository-url>
cd "IOP PROJECT"
chmod +x build.sh
./build.sh
```

### CMake (Any Platform)
```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

---

## 13. Download and Setup Instructions

If you downloaded the ZIP archive:
1. Extract the archive to a folder on your computer.
2. Open a terminal in the extracted folder.
3. Run `build.bat` (Windows) or `./build.sh` (Linux/macOS) to compile and verify the tests.

---

## 14. Environment Variable Configuration

Copy `.env.example` if you want to customize the data directory:
```env
IOP_DATA_DIR=./data
```
By default, the application checks `./data/` first and falls back to the current working directory.

---

## 15. API Key Configuration

This application runs completely offline using local data files and does **not** require any external API keys or credentials.

---

## 16. Database Configuration & Initialization

No external database server is required. Data is stored in:
- `data/flights.txt`: CSV format (`FlightID,Origin,Destination,YYYY-MM-DD,HH:MM,Gate,Status`)
- `data/all_flights.txt`: Sectioned seat layout (`#FLIGHT <ID>` ... `#END`)

To reset or start fresh, back up `data/` and provide empty `flights.txt` and `all_flights.txt` files.

---

## 17. How to Run the Application

- **Windows**:
  ```cmd
  build\airline_system.exe
  ```
- **Linux / macOS**:
  ```bash
  ./build/airline_system
  ```
- **Docker**:
  ```bash
  docker build -t airline-system .
  docker run -it --rm airline-system
  ```

---

## 18. How to Use the Application

1. At the **Main Menu**, choose:
   - `1` for **Flight Management** (Add, Update, Delete, Display All, Search by Route/Status/Airport/Date+Airport).
   - `2` for **Seat Booking** (enter a valid Flight ID such as `AI6000` or `AI420`, then Show, Book, Cancel, or Save & Return).
   - `3` to **Exit**.
2. Seat codes follow `A1`–`D4` for Business Class and `E1`–`T6` for Economy Class.

---

## 19. How to Build the Application

- **Windows**: `build.bat`
- **Linux/macOS**: `./build.sh` or `make`
- **CMake**: `cmake -B build && cmake --build build`

---

## 20. How to Run Tests

- **Windows**: `build.bat` (builds and runs `build\test_runner.exe`)
- **Linux/macOS**: `make test` or `./build/test_runner`

---

## 21. Production Configuration & Deployment

Because this is a local/terminal C++ application, deployment options include:
- **Standalone Binary Distribution**: Distribute the compiled `airline_system` executable alongside the `data/` directory.
- **Containerized CLI / SSH Bastion**: Use the included `Dockerfile` to run in an isolated container with a mounted persistent volume (`-v /host/data:/app/data`).

---

## 22. Troubleshooting & Common Errors

| Issue | Cause | Solution |
| --- | --- | --- |
| `g++ is not recognized` | Compiler not in `PATH` | Install MinGW/GCC and add its `bin` folder to `PATH`. |
| `Could not load flights.txt` | Running from wrong directory | Run from the project root or set `IOP_DATA_DIR` to the `data/` path. |
| Garbled colors on older Windows terminals | Legacy console host | Use Windows Terminal, PowerShell, or Windows 10/11 CMD. |

---

## 23. Security Information

See [SECURITY.md](SECURITY.md) for details on input bounds, atomic-style file writes, path traversal prevention, and shell-free screen clearing.

---

## 24. Future Enhancements

- Passenger name/PNR association per booked seat.
- Multi-hop (2+ stops) route planning.
- JSON/SQLite storage backend option.

---

## 25. Contributing Guidelines

See [CONTRIBUTING.md](CONTRIBUTING.md).

---

## 26. License Information

No license has been selected by the project owner. All rights remain reserved unless a `LICENSE` file is added by the repository owner.

---

## 27. Author Information

Project maintained in the local repository by the project owner.
