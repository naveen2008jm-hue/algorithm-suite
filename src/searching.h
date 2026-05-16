
#pragma once
#include <vector>

// ============================================================
//  BINARY SEARCH — O(log n) time, O(1) space
//  Precondition: arr must be sorted in ascending order
// ============================================================
namespace binsearch {

/**
 * Classic iterative binary search.
 * Returns index of target in arr, or -1 if not found.
 */
int search(const std::vector<int>& arr, int target) {
    int lo = 0, hi = (int)arr.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;   // avoids (lo+hi) overflow
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) lo = mid + 1;
        else                        hi = mid - 1;
    }
    return -1;
}

/**
 * Lower-bound binary search.
 * Returns the first index where arr[index] >= target.
 * Returns arr.size() if all elements are less than target.
 */
int lowerBound(const std::vector<int>& arr, int target) {
    int lo = 0, hi = (int)arr.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] < target) lo = mid + 1;
        else                   hi = mid;
    }
    return lo;
}

/**
 * Upper-bound binary search.
 * Returns the first index where arr[index] > target.
 * Returns arr.size() if all elements are <= target.
 */
int upperBound(const std::vector<int>& arr, int target) {
    int lo = 0, hi = (int)arr.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] <= target) lo = mid + 1;
        else                    hi = mid;
    }
    return lo;
}

/**
 * Count occurrences of target in a sorted array using two binary searches.
 * O(log n) time.
 */
int countOccurrences(const std::vector<int>& arr, int target) {
    int lo = lowerBound(arr, target);
    int hi = upperBound(arr, target);
    return hi - lo;
}

} // namespace binsearch
