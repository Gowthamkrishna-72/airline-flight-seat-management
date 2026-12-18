@echo off
setlocal enabledelayedexpansion

if not exist build mkdir build

echo [1/3] Building main application...
g++ -std=c++11 -Wall -Wextra -Werror -O2 src\main.cpp src\flight.cpp src\seats.cpp src\utils.cpp -o build\airline_system.exe
if errorlevel 1 (
    echo Build failed!
    exit /b 1
)

echo [2/3] Building test suite...
g++ -std=c++11 -Wall -Wextra -Werror -O2 tests\test_main.cpp src\flight.cpp src\seats.cpp src\utils.cpp -o build\test_runner.exe
if errorlevel 1 (
    echo Test build failed!
    exit /b 1
)

echo [3/3] Running tests...
build\test_runner.exe
if errorlevel 1 (
    echo Tests failed!
    exit /b 1
)

echo.
echo Build and tests succeeded! Run: build\airline_system.exe
endlocal
