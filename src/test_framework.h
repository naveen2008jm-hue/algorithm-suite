
#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <numeric>

// ============================================================
//  Lightweight test framework
// ============================================================
namespace testing {

struct TestResult {
    std::string name;
    bool        passed;
    std::string message;
};

static std::vector<TestResult> results;
static int passed_count = 0;
static int failed_count = 0;

// Overload for int: prints expected vs actual on failure
inline void expect_eq(const std::string& test_name, int expected, int actual) {
    bool ok = (expected == actual);
    std::string msg;
    if (!ok) {
        msg = "Expected: " + std::to_string(expected)
            + "  Got: "    + std::to_string(actual);
    }
    results.push_back({test_name, ok, msg});
    if (ok) ++passed_count; else ++failed_count;
}

// Overload for vector<int>: checks equality without streaming the vector
inline void expect_eq(const std::string& test_name,
                      const std::vector<int>& expected,
                      const std::vector<int>& actual) {
    bool ok = (expected == actual);
    std::string msg;
    if (!ok) {
        msg = "Vectors differ (expected size "
            + std::to_string(expected.size())
            + ", got size " + std::to_string(actual.size()) + ")";
    }
    results.push_back({test_name, ok, msg});
    if (ok) ++passed_count; else ++failed_count;
}

inline void expect_true(const std::string& test_name,
                        bool condition,
                        const std::string& msg = "") {
    results.push_back({test_name, condition, condition ? "" : msg});
    if (condition) ++passed_count; else ++failed_count;
}

inline void print_summary() {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "  TEST RESULTS\n";
    std::cout << std::string(60, '=') << "\n";
    for (size_t i = 0; i < results.size(); ++i) {
        const TestResult& r = results[i];
        std::cout << (r.passed ? "  [PASS] " : "  [FAIL] ") << r.name;
        if (!r.passed) std::cout << "\n         -> " << r.message;
        std::cout << "\n";
    }
    std::cout << std::string(60, '-') << "\n";
    std::cout << "  Total: " << (passed_count + failed_count)
              << "  |  Passed: " << passed_count
              << "  |  Failed: " << failed_count << "\n";
    std::cout << std::string(60, '=') << "\n\n";
}

} // namespace testing


// ============================================================
//  Runtime benchmarking utility
// ============================================================
namespace bench {

using Clock = std::chrono::high_resolution_clock;

template<typename Fn>
double measure_us(Fn fn) {
    typename Clock::time_point t0 = Clock::now();
    fn();
    typename Clock::time_point t1 = Clock::now();
    return std::chrono::duration<double, std::micro>(t1 - t0).count();
}

template<typename Fn>
double measure_avg_us(Fn fn, int runs = 5, int warmup = 1) {
    for (int i = 0; i < warmup; ++i) fn();
    double total = 0;
    for (int i = 0; i < runs; ++i) total += measure_us(fn);
    return total / runs;
}

inline void print_bench(const std::string& label, int n, double us) {
    std::cout << std::setw(35) << std::left << label
              << "  n=" << std::setw(8) << n
              << "  "   << std::fixed << std::setprecision(2)
              << std::setw(10) << us << " us\n";
}

} // namespace bench
