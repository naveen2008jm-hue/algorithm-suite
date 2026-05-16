# Algorithm Suite — Sorting | Searching | DP | Greedy

A self-contained C++ project demonstrating five classic algorithms:
**MergeSort**, **QuickSort**, **Binary Search**, **0/1 Knapsack (DP)**, and **Interval Scheduling (Greedy + Weighted DP)**.

Each algorithm includes correctness tests and runtime benchmarks across multiple input sizes.

---

## Environment Requirements

| Requirement | Minimum Version | Notes |
|---|---|---|
| **Compiler** | g++ 6.3 (MinGW-w64) | Standard: `-std=c++11` or newer |
| **OS** | Windows 10 / Linux / macOS | Portable POSIX-compatible code |
| **Make** | Optional | `make` (Linux/macOS) or MinGW `mingw32-make` |
| **CMake** | Optional (≥ 3.10) | Alternative build system |
| **Python** | 3.8+ (Optional) | Only needed to regenerate the DOCX report |

> **Windows users:** Download MinGW-w64 from https://www.mingw-w64.org/ and add `C:\mingw\bin` to your `PATH`.

---

## Project Structure

```
intern 2/
├── src/
│   ├── sorting.h              # MergeSort + QuickSort implementations
│   ├── searching.h            # Binary search (classic, bounds, count)
│   ├── knapsack.h             # 0/1 Knapsack DP (full table + space-optimized)
│   ├── interval_scheduling.h  # Greedy activity selection + weighted DP
│   ├── test_framework.h       # Lightweight test + benchmark framework
│   └── main.cpp               # Test runner + runtime benchmarks
├── tests/
│   └── test_inputs.txt        # Human-readable sample test inputs
├── docs/
│   ├── sample_output.txt      # Captured program output
│   └── Algorithm_Suite.docx   # Full project report (DOCX)
├── build/
│   └── algorithm_suite.exe    # Compiled binary (Windows)
├── Makefile                   # Linux/macOS build
├── CMakeLists.txt             # CMake build (cross-platform)
├── build.bat                  # Windows one-click build script
├── generate_report.py         # Generates Algorithm_Suite.docx
└── README.md                  # This file
```

---

## Build Instructions

### Option 1 — Direct g++ (Simplest)

**Windows (PowerShell / CMD):**
```bat
mkdir build
g++ -std=c++11 -O2 -Wall src/main.cpp -o build/algorithm_suite.exe -I src
.\build\algorithm_suite.exe
```

**Linux / macOS (bash):**
```bash
mkdir -p build
g++ -std=c++11 -O2 -Wall src/main.cpp -o build/algorithm_suite -I src
./build/algorithm_suite
```

### Option 2 — Windows Batch Script
```bat
build.bat
```
This creates the `build/` directory, compiles, and runs automatically.

### Option 3 — Make (Linux / macOS / MinGW on Windows)

```bash
make          # Build and run
make build    # Build only
make clean    # Remove build artifacts
make run      # Run the compiled binary
```

On Windows with MinGW:
```bat
mingw32-make
```

### Option 4 — CMake (Cross-Platform)

```bash
cmake -B build_cmake -S .
cmake --build build_cmake
./build_cmake/algorithm_suite       # Linux/macOS
.\build_cmake\algorithm_suite.exe  # Windows
```

---

## Compiler Flags Explained

| Flag | Meaning |
|---|---|
| `-std=c++11` | Use C++11 standard (compatible with MinGW 6.3+) |
| `-O2` | Optimization level 2 — needed for accurate benchmarks |
| `-Wall` | Enable all common warnings |
| `-I src` | Add `src/` to include search path for headers |

---

## Running the Program

```
.\build\algorithm_suite.exe
```

**Expected output structure:**
```
============================================================
  ALGORITHM SUITE: Sorting | Searching | DP | Greedy
============================================================

  [SORTING TESTS]   [BINARY SEARCH TESTS]   [KNAPSACK TESTS]   [INTERVAL TESTS]

  TEST RESULTS
  [PASS] MergeSort: basic 9-element array
  [PASS] QuickSort: random 10000 elements
  ...
  Total: 47  |  Passed: 47  |  Failed: 0

  RUNTIME BENCHMARKS
  MergeSort     n=100000    ~26000 us
  QuickSort     n=100000    ~9900  us
  ...
```

---

## Algorithms & Complexity

| Algorithm | File | Paradigm | Time | Space |
|---|---|---|---|---|
| MergeSort | `sorting.h` | Divide & Conquer | O(n log n) | O(n) |
| QuickSort | `sorting.h` | Divide & Conquer | O(n log n) avg | O(log n) |
| Binary Search | `searching.h` | Decrease & Conquer | O(log n) | O(1) |
| 0/1 Knapsack | `knapsack.h` | Dynamic Programming | O(n × W) | O(W) |
| Activity Selection | `interval_scheduling.h` | Greedy | O(n log n) | O(n) |
| Weighted Interval | `interval_scheduling.h` | DP | O(n log n) | O(n) |

---

## Generating the DOCX Report

Requires Python 3.8+ with `python-docx`:

```bash
pip install python-docx
python generate_report.py
```

Output: `docs/Algorithm_Suite.docx`

---

## Troubleshooting

| Problem | Solution |
|---|---|
| `g++ not found` | Install MinGW-w64 and add to PATH |
| `fatal error: optional` | Use `-std=c++11` not `-std=c++17` (old MinGW) |
| `No such file or directory: build/` | Run `mkdir build` before compiling |
| `0.00 us` in benchmarks | Normal — binary search is sub-microsecond; increase runs or use larger arrays |
| Executable won't run | Ensure you're in the project root directory |

---

## Test Summary

- **47 total test cases**  
- **47 passed, 0 failed**
- Tests cover: empty arrays, single elements, duplicates, large random arrays, edge cases, and cross-validation between algorithm variants.
