
#pragma once
#include <vector>
#include <algorithm>
#include <string>
#include <numeric>
#include <climits>

// ============================================================
//  INTERVAL SCHEDULING (Activity Selection) — Greedy
//  Time: O(n log n)  Space: O(n)
// ============================================================
namespace interval {

struct Activity {
    std::string name;
    int start;
    int finish;
};

struct Result {
    std::vector<int> selected;  // indices of selected activities (0-based)
    int count;                  // number of activities scheduled
    int totalSpan;              // total time span covered
};

/**
 * Classic greedy Activity-Selection Problem.
 *
 * Selects the maximum number of non-overlapping intervals by always
 * choosing the activity that finishes earliest.
 *
 * Two activities i and j are compatible if they do NOT overlap:
 *   finish[i] <= start[j]
 *
 * Complexity: O(n log n) due to sorting; selection loop is O(n)
 */
Result schedule(std::vector<Activity> activities) {
    int n = (int)activities.size();

    Result res;
    res.count    = 0;
    res.totalSpan = 0;
    if (n == 0) return res;

    // Create index array and sort by finish time (greedy criterion)
    std::vector<int> idx(n);
    for (int i = 0; i < n; ++i) idx[i] = i;
    std::sort(idx.begin(), idx.end(), [&](int a, int b) {
        return activities[a].finish < activities[b].finish;
    });

    int lastFinish = INT_MIN;
    for (int i = 0; i < n; ++i) {
        int ai = idx[i];
        if (activities[ai].start >= lastFinish) {
            res.selected.push_back(ai);
            lastFinish = activities[ai].finish;
        }
    }

    res.count = (int)res.selected.size();
    if (!res.selected.empty()) {
        int earliest = INT_MAX, latest = INT_MIN;
        for (int k = 0; k < (int)res.selected.size(); ++k) {
            int i = res.selected[k];
            if (activities[i].start  < earliest) earliest = activities[i].start;
            if (activities[i].finish > latest)   latest   = activities[i].finish;
        }
        res.totalSpan = latest - earliest;
    }

    return res;
}

/**
 * Weighted Interval Scheduling — DP approach.
 * Selects a subset of non-overlapping intervals to maximize total weight.
 * Time: O(n log n)  Space: O(n)
 *
 * @param activities  List of activities
 * @param weights     Weight/value of each activity (parallel array)
 * @return  Maximum total weight achievable
 */
int weightedSchedule(std::vector<Activity> activities, std::vector<int> weights) {
    int n = (int)activities.size();
    if (n == 0) return 0;

    // Sort by finish time
    std::vector<int> idx(n);
    for (int i = 0; i < n; ++i) idx[i] = i;
    std::sort(idx.begin(), idx.end(), [&](int a, int b) {
        return activities[a].finish < activities[b].finish;
    });

    std::vector<Activity> sorted_act(n);
    std::vector<int>      sorted_w(n);
    for (int i = 0; i < n; ++i) {
        sorted_act[i] = activities[idx[i]];
        sorted_w[i]   = weights[idx[i]];
    }

    // latestCompatible(i): last j < i where sorted_act[j].finish <= sorted_act[i].start
    // Returns -1 if none exists.
    // Implemented as a nested function via lambda (C++11 compatible)
    std::vector<int> p(n, -1);
    for (int i = 1; i < n; ++i) {
        int lo = 0, hi = i - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (sorted_act[mid].finish <= sorted_act[i].start) {
                p[i] = mid;   // candidate; try to find a later one
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
    }

    // dp[i] = max weight using first i+1 activities
    std::vector<int> dp(n, 0);
    dp[0] = sorted_w[0];
    for (int i = 1; i < n; ++i) {
        int include = sorted_w[i];
        if (p[i] >= 0) include += dp[p[i]];
        dp[i] = std::max(dp[i - 1], include);
    }
    return dp[n - 1];
}

} // namespace interval
