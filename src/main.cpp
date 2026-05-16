
#include "sorting.h"
#include "searching.h"
#include "knapsack.h"
#include "interval_scheduling.h"
#include "test_framework.h"

#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <string>
#include <numeric>

using namespace std;

// ─────────────────────────────────────────────────────────────
//  Helpers
// ─────────────────────────────────────────────────────────────
vector<int> make_random(int n, int seed = 42, int lo = 0, int hi = 100000) {
    mt19937 rng(seed);
    uniform_int_distribution<int> dist(lo, hi);
    vector<int> v(n);
    for (int i = 0; i < n; ++i) v[i] = dist(rng);
    return v;
}

vector<int> make_sorted(int n) {
    vector<int> v(n);
    for (int i = 0; i < n; ++i) v[i] = i;
    return v;
}

vector<int> make_reverse_sorted(int n) {
    vector<int> v(n);
    for (int i = 0; i < n; ++i) v[i] = n - 1 - i;
    return v;
}

bool is_sorted_check(const vector<int>& v) {
    for (int i = 1; i < (int)v.size(); ++i)
        if (v[i] < v[i-1]) return false;
    return true;
}

// ─────────────────────────────────────────────────────────────
//  SORTING TESTS
// ─────────────────────────────────────────────────────────────
void test_sorting() {
    cout << "\n" << string(60, '-') << "\n";
    cout << "  SORTING TESTS\n";
    cout << string(60, '-') << "\n";

    // --- MergeSort ---
    {
        vector<int> v = {5, 3, 8, 1, 9, 2, 7, 4, 6};
        vector<int> expected = {1,2,3,4,5,6,7,8,9};
        mergesort::sort(v);
        testing::expect_eq("MergeSort: basic 9-element array", expected, v);
    }
    {
        vector<int> v;
        mergesort::sort(v);
        testing::expect_true("MergeSort: empty array", v.empty());
    }
    {
        vector<int> v = {42};
        mergesort::sort(v);
        vector<int> expected = {42};
        testing::expect_eq("MergeSort: single element", expected, v);
    }
    {
        vector<int> v = {1, 1, 1, 1};
        mergesort::sort(v);
        vector<int> expected = {1,1,1,1};
        testing::expect_eq("MergeSort: all duplicates", expected, v);
    }
    {
        vector<int> v = make_reverse_sorted(1000);
        mergesort::sort(v);
        testing::expect_true("MergeSort: reverse-sorted 1000 elements", is_sorted_check(v));
    }
    {
        vector<int> v = make_random(10000);
        mergesort::sort(v);
        testing::expect_true("MergeSort: random 10000 elements", is_sorted_check(v));
    }
    {
        vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6, 5};
        vector<int> expected = v;
        sort(expected.begin(), expected.end());
        mergesort::sort(v);
        testing::expect_eq("MergeSort: sorted result matches std::sort", expected, v);
    }

    // --- QuickSort ---
    {
        vector<int> v = {5, 3, 8, 1, 9, 2, 7, 4, 6};
        quicksort::sort(v);
        testing::expect_true("QuickSort: basic 9-element array", is_sorted_check(v));
    }
    {
        vector<int> v;
        quicksort::sort(v);
        testing::expect_true("QuickSort: empty array", v.empty());
    }
    {
        vector<int> v = {42};
        quicksort::sort(v);
        vector<int> expected = {42};
        testing::expect_eq("QuickSort: single element", expected, v);
    }
    {
        vector<int> v = make_sorted(1000);
        quicksort::sort(v);
        testing::expect_true("QuickSort: already-sorted 1000 elements (median-of-3)", is_sorted_check(v));
    }
    {
        vector<int> v = make_reverse_sorted(1000);
        quicksort::sort(v);
        testing::expect_true("QuickSort: reverse-sorted 1000 elements", is_sorted_check(v));
    }
    {
        vector<int> v = make_random(10000);
        quicksort::sort(v);
        testing::expect_true("QuickSort: random 10000 elements", is_sorted_check(v));
    }
    {
        vector<int> v(5000, 7);
        quicksort::sort(v);
        testing::expect_true("QuickSort: all-same 5000 elements", is_sorted_check(v));
    }
}

// ─────────────────────────────────────────────────────────────
//  SEARCHING TESTS
// ─────────────────────────────────────────────────────────────
void test_searching() {
    cout << "\n" << string(60, '-') << "\n";
    cout << "  BINARY SEARCH TESTS\n";
    cout << string(60, '-') << "\n";

    vector<int> arr = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};

    testing::expect_eq("BinarySearch: find first element",  0,  binsearch::search(arr, 1));
    testing::expect_eq("BinarySearch: find last element",   9,  binsearch::search(arr, 19));
    testing::expect_eq("BinarySearch: find middle element", 4,  binsearch::search(arr, 9));
    testing::expect_eq("BinarySearch: target not present", -1,  binsearch::search(arr, 6));
    testing::expect_eq("BinarySearch: target < all",       -1,  binsearch::search(arr, 0));
    testing::expect_eq("BinarySearch: target > all",       -1,  binsearch::search(arr, 100));

    vector<int> empty_arr;
    testing::expect_eq("BinarySearch: empty array", -1, binsearch::search(empty_arr, 5));

    vector<int> single = {42};
    testing::expect_eq("BinarySearch: single element found",      0, binsearch::search(single, 42));
    testing::expect_eq("BinarySearch: single element not found", -1, binsearch::search(single, 7));

    vector<int> dups = {2, 2, 4, 4, 4, 6, 6, 8};
    testing::expect_eq("LowerBound: first 4 at index 2",        2, binsearch::lowerBound(dups, 4));
    testing::expect_eq("UpperBound: past-end of 4 at index 5",  5, binsearch::upperBound(dups, 4));
    testing::expect_eq("CountOccurrences: three 4s",            3, binsearch::countOccurrences(dups, 4));
    testing::expect_eq("CountOccurrences: value absent",        0, binsearch::countOccurrences(dups, 5));

    vector<int> large = make_sorted(100000);
    testing::expect_eq("BinarySearch: found in 100K array", 77777, binsearch::search(large, 77777));
    testing::expect_eq("BinarySearch: not in 100K array",   -1,    binsearch::search(large, 999999));
}

// ─────────────────────────────────────────────────────────────
//  KNAPSACK TESTS
// ─────────────────────────────────────────────────────────────
void test_knapsack() {
    cout << "\n" << string(60, '-') << "\n";
    cout << "  KNAPSACK DP TESTS\n";
    cout << string(60, '-') << "\n";

    {
        vector<knapsack::Item> items;
        items.push_back({"item1", 2, 6});
        items.push_back({"item2", 2, 10});
        items.push_back({"item3", 3, 12});
        knapsack::Result res = knapsack::solve(items, 5);
        testing::expect_eq("Knapsack: classic textbook max value", 22, res.maxValue);
        testing::expect_eq("Knapsack: classic textbook weight",     5, res.totalWeight);
    }

    {
        vector<knapsack::Item> items;
        items.push_back({"gold", 3, 100});
        knapsack::Result res = knapsack::solve(items, 10);
        testing::expect_eq("Knapsack: single item fits",     100, res.maxValue);
        testing::expect_eq("Knapsack: single item count",      1, (int)res.chosen.size());
    }

    {
        vector<knapsack::Item> items;
        items.push_back({"boulder", 50, 500});
        knapsack::Result res = knapsack::solve(items, 10);
        testing::expect_eq("Knapsack: nothing fits -- value 0",  0, res.maxValue);
        testing::expect_eq("Knapsack: nothing fits -- no items", 0, (int)res.chosen.size());
    }

    {
        vector<knapsack::Item> items;
        items.push_back({"a", 1, 10});
        items.push_back({"b", 2, 20});
        knapsack::Result res = knapsack::solve(items, 0);
        testing::expect_eq("Knapsack: zero capacity", 0, res.maxValue);
    }

    {
        vector<knapsack::Item> items;
        items.push_back({"a", 1, 5});
        items.push_back({"b", 2, 10});
        items.push_back({"c", 3, 15});
        knapsack::Result res = knapsack::solve(items, 100);
        testing::expect_eq("Knapsack: all items fit",       30, res.maxValue);
        testing::expect_eq("Knapsack: all items selected",   3, (int)res.chosen.size());
    }

    {
        vector<knapsack::Item> items;
        items.push_back({"A", 1, 1});
        items.push_back({"B", 3, 4});
        items.push_back({"C", 4, 5});
        items.push_back({"D", 2, 3});
        int full_val = knapsack::solve(items, 6).maxValue;
        int opt_val  = knapsack::solveOptimized(items, 6);
        testing::expect_eq("Knapsack: space-optimized == full DP", full_val, opt_val);
    }

    {
        vector<knapsack::Item> items;
        for (int i = 1; i <= 20; ++i) {
            knapsack::Item it;
            it.name   = "item" + to_string(i);
            it.weight = i;
            it.value  = i * i;
            items.push_back(it);
        }
        knapsack::Result res = knapsack::solve(items, 50);
        int opt = knapsack::solveOptimized(items, 50);
        testing::expect_eq("Knapsack: large instance full==opt", res.maxValue, opt);
        testing::expect_true("Knapsack: large instance positive value", res.maxValue > 0);
    }
}

// ─────────────────────────────────────────────────────────────
//  INTERVAL SCHEDULING TESTS
// ─────────────────────────────────────────────────────────────
void test_interval_scheduling() {
    cout << "\n" << string(60, '-') << "\n";
    cout << "  INTERVAL SCHEDULING TESTS\n";
    cout << string(60, '-') << "\n";

    {
        vector<interval::Activity> acts;
        acts.push_back({"A",  1,  4});
        acts.push_back({"B",  3,  5});
        acts.push_back({"C",  0,  6});
        acts.push_back({"D",  5,  7});
        acts.push_back({"E",  3,  9});
        acts.push_back({"F",  5, 10});
        acts.push_back({"G",  6, 11});
        acts.push_back({"H",  8, 12});
        acts.push_back({"I",  8, 11});
        acts.push_back({"J",  2, 14});
        acts.push_back({"K", 12, 16});
        interval::Result res = interval::schedule(acts);
        testing::expect_true("IntervalScheduling: classic -- count >= 4", res.count >= 4);
    }

    {
        vector<interval::Activity> acts;
        acts.push_back({"a", 0, 1});
        acts.push_back({"b", 1, 2});
        acts.push_back({"c", 2, 3});
        acts.push_back({"d", 3, 4});
        interval::Result res = interval::schedule(acts);
        testing::expect_eq("IntervalScheduling: all non-overlapping selected", 4, res.count);
    }

    {
        vector<interval::Activity> acts;
        acts.push_back({"a", 0, 10});
        acts.push_back({"b", 1, 11});
        acts.push_back({"c", 2, 12});
        acts.push_back({"d", 3, 13});
        interval::Result res = interval::schedule(acts);
        testing::expect_eq("IntervalScheduling: all overlapping -- pick 1", 1, res.count);
    }

    {
        vector<interval::Activity> acts;
        interval::Result res = interval::schedule(acts);
        testing::expect_eq("IntervalScheduling: empty input", 0, res.count);
    }

    {
        vector<interval::Activity> acts;
        acts.push_back({"solo", 5, 10});
        interval::Result res = interval::schedule(acts);
        testing::expect_eq("IntervalScheduling: single activity", 1, res.count);
    }

    {
        vector<interval::Activity> acts;
        acts.push_back({"A", 0, 3});
        acts.push_back({"B", 1, 4});
        acts.push_back({"C", 3, 6});
        acts.push_back({"D", 2, 8});
        acts.push_back({"E", 6, 9});
        vector<int> weights = {3, 5, 4, 2, 7};
        int w = interval::weightedSchedule(acts, weights);
        testing::expect_eq("WeightedInterval: optimal value", 14, w);
    }
}

// ─────────────────────────────────────────────────────────────
//  RUNTIME BENCHMARKS
// ─────────────────────────────────────────────────────────────
void run_benchmarks() {
    cout << "\n" << string(60, '=') << "\n";
    cout << "  RUNTIME BENCHMARKS (avg over 5 runs)\n";
    cout << string(60, '=') << "\n";

    int sizes[] = {1000, 10000, 100000, 500000};
    int nsizes  = 4;

    // -- Sorting benchmarks --
    cout << "\n  [Sorting -- Random Input]\n";
    cout << string(60, '-') << "\n";
    for (int si = 0; si < nsizes; ++si) {
        int n = sizes[si];
        vector<int> base = make_random(n);

        bench::print_bench("MergeSort", n,
            bench::measure_avg_us([&]{
                vector<int> v = base;
                mergesort::sort(v);
            }));

        bench::print_bench("QuickSort", n,
            bench::measure_avg_us([&]{
                vector<int> v = base;
                quicksort::sort(v);
            }));

        bench::print_bench("std::sort (baseline)", n,
            bench::measure_avg_us([&]{
                vector<int> v = base;
                sort(v.begin(), v.end());
            }));

        cout << "\n";
    }

    cout << "\n  [Sorting -- Already Sorted (stress test)]\n";
    cout << string(60, '-') << "\n";
    int stress_sizes[] = {1000, 10000, 100000};
    for (int si = 0; si < 3; ++si) {
        int n = stress_sizes[si];
        vector<int> base = make_sorted(n);

        bench::print_bench("MergeSort (sorted input)", n,
            bench::measure_avg_us([&]{
                vector<int> v = base;
                mergesort::sort(v);
            }));

        bench::print_bench("QuickSort median-of-3 (sorted)", n,
            bench::measure_avg_us([&]{
                vector<int> v = base;
                quicksort::sort(v);
            }));
        cout << "\n";
    }

    // -- Searching benchmarks --
    cout << "\n  [Binary Search]\n";
    cout << string(60, '-') << "\n";
    for (int si = 0; si < nsizes; ++si) {
        int n = sizes[si];
        vector<int> arr = make_sorted(n);
        int target = n / 2;

        bench::print_bench("BinarySearch (found)", n,
            bench::measure_avg_us([&]{
                binsearch::search(arr, target);
            }, 100, 10));

        bench::print_bench("BinarySearch (not found)", n,
            bench::measure_avg_us([&]{
                binsearch::search(arr, n + 1);
            }, 100, 10));
        cout << "\n";
    }

    // -- Knapsack benchmarks --
    cout << "\n  [0/1 Knapsack DP]\n";
    cout << string(60, '-') << "\n";
    int ksizes[] = {50, 100, 500};
    for (int si = 0; si < 3; ++si) {
        int n        = ksizes[si];
        int capacity = n * 5;

        vector<knapsack::Item> items;
        mt19937 rng(123);
        uniform_int_distribution<int> wd(1, 50), vd(1, 200);
        for (int i = 0; i < n; ++i) {
            knapsack::Item it;
            it.name   = "i" + to_string(i);
            it.weight = wd(rng);
            it.value  = vd(rng);
            items.push_back(it);
        }

        bench::print_bench("Knapsack full DP", n,
            bench::measure_avg_us([&]{
                knapsack::solve(items, capacity);
            }));

        bench::print_bench("Knapsack space-optimized", n,
            bench::measure_avg_us([&]{
                knapsack::solveOptimized(items, capacity);
            }));
        cout << "\n";
    }

    // -- Interval Scheduling benchmarks --
    cout << "\n  [Interval Scheduling (Greedy)]\n";
    cout << string(60, '-') << "\n";
    int isizes[] = {1000, 10000, 100000};
    for (int si = 0; si < 3; ++si) {
        int n = isizes[si];
        mt19937 rng(99);
        uniform_int_distribution<int> sd(0, 10000);

        vector<interval::Activity> acts;
        acts.reserve(n);
        for (int i = 0; i < n; ++i) {
            int s = sd(rng);
            int f = s + sd(rng) % 200 + 1;
            interval::Activity a;
            a.name   = "a" + to_string(i);
            a.start  = s;
            a.finish = f;
            acts.push_back(a);
        }

        bench::print_bench("IntervalScheduling", n,
            bench::measure_avg_us([&]{
                interval::schedule(acts);
            }));
        cout << "\n";
    }
}

// ─────────────────────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────────────────────
int main() {
    cout << "\n" << string(60, '=') << "\n";
    cout << "  ALGORITHM SUITE: Sorting | Searching | DP | Greedy\n";
    cout << string(60, '=') << "\n";

    test_sorting();
    test_searching();
    test_knapsack();
    test_interval_scheduling();

    testing::print_summary();

    run_benchmarks();

    return (testing::failed_count > 0) ? 1 : 0;
}
