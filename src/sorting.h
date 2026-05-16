
#pragma once
#include <vector>
#include <algorithm>

// ============================================================
//  MERGE SORT — O(n log n) time, O(n) space
// ============================================================
namespace mergesort {

void merge(std::vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<int> L(arr.begin() + left, arr.begin() + left + n1);
    std::vector<int> R(arr.begin() + mid + 1, arr.begin() + mid + 1 + n2);

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else               arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void sort(std::vector<int>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    sort(arr, left, mid);
    sort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

// Convenience wrapper
void sort(std::vector<int>& arr) {
    if (!arr.empty()) sort(arr, 0, (int)arr.size() - 1);
}

} // namespace mergesort


// ============================================================
//  QUICK SORT — O(n log n) average, O(n²) worst, O(log n) space
// ============================================================
namespace quicksort {

// Median-of-three pivot selection to avoid worst-case on sorted input
int medianOfThree(std::vector<int>& arr, int low, int high) {
    int mid = low + (high - low) / 2;
    if (arr[low] > arr[mid])  std::swap(arr[low], arr[mid]);
    if (arr[low] > arr[high]) std::swap(arr[low], arr[high]);
    if (arr[mid] > arr[high]) std::swap(arr[mid], arr[high]);
    // arr[mid] is now the median; place pivot at high-1
    std::swap(arr[mid], arr[high]);
    return arr[high];
}

int partition(std::vector<int>& arr, int low, int high) {
    int pivot = medianOfThree(arr, low, high);
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

void sort(std::vector<int>& arr, int low, int high) {
    if (low >= high) return;
    int pi = partition(arr, low, high);
    sort(arr, low, pi - 1);
    sort(arr, pi + 1, high);
}

// Convenience wrapper
void sort(std::vector<int>& arr) {
    if (!arr.empty()) sort(arr, 0, (int)arr.size() - 1);
}

} // namespace quicksort
