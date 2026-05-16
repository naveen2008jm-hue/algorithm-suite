
@echo off
setlocal

REM ─────────────────────────────────────────────────────
REM  Build & Run Script for Algorithm Suite
REM  Requires: g++ (MinGW) or MSVC (cl.exe) in PATH
REM ─────────────────────────────────────────────────────

set SRC=src\main.cpp
set OUT=build\algorithm_suite.exe
set FLAGS=-std=c++17 -O2 -Wall -Wextra

REM Create build directory if needed
if not exist build mkdir build

echo.
echo [1/2] Compiling with g++ ...
g++ %FLAGS% %SRC% -o %OUT% -I src

if errorlevel 1 (
    echo.
    echo [ERROR] Compilation failed. Check that g++ is in your PATH.
    echo         (Download MinGW-w64 from https://www.mingw-w64.org/ if needed)
    pause
    exit /b 1
)

echo [OK]  Compiled successfully: %OUT%
echo.
echo [2/2] Running tests and benchmarks ...
echo ────────────────────────────────────────────────────────────
%OUT%

echo.
echo Done. Exit code: %errorlevel%
pause
