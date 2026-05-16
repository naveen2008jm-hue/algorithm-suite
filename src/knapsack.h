
#pragma once
#include <vector>
#include <algorithm>
#include <string>

// ============================================================
//  0/1 KNAPSACK — Dynamic Programming
//  Time: O(n * W)   Space: O(n * W)  → space-optimized to O(W)
// ============================================================
namespace knapsack {

struct Item {
    std::string name;
    int weight;
    int value;
};

struct Result {
    int maxValue;           // optimal total value
    int totalWeight;        // total weight used
    std::vector<int> chosen; // indices of items selected
};

/**
 * Solves the 0/1 Knapsack problem with item-tracking via backtracking.
 *
 * @param items   List of items (name, weight, value)
 * @param capacity  Knapsack capacity
 * @return  Result containing max value, weight used, and selected item indices
 *
 * Complexity: O(n * W) time and space (full DP table kept for backtracking)
 */
Result solve(const std::vector<Item>& items, int capacity) {
    int n = (int)items.size();

    // dp[i][w] = max value using first i items with capacity w
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(capacity + 1, 0));

    for (int i = 1; i <= n; ++i) {
        const Item& it = items[i - 1];
        for (int w = 0; w <= capacity; ++w) {
            dp[i][w] = dp[i - 1][w]; // don't take item i
            if (it.weight <= w) {
                int take = dp[i - 1][w - it.weight] + it.value;
                if (take > dp[i][w]) dp[i][w] = take;
            }
        }
    }

    // Backtrack to find which items were chosen
    Result res;
    res.maxValue = dp[n][capacity];
    res.totalWeight = 0;

    int w = capacity;
    for (int i = n; i >= 1; --i) {
        if (dp[i][w] != dp[i - 1][w]) {
            res.chosen.push_back(i - 1);       // 0-based item index
            w -= items[i - 1].weight;
            res.totalWeight += items[i - 1].weight;
        }
    }
    std::reverse(res.chosen.begin(), res.chosen.end());
    return res;
}

/**
 * Space-optimized knapsack (O(W) space) — value only, no item tracking.
 */
int solveOptimized(const std::vector<Item>& items, int capacity) {
    std::vector<int> dp(capacity + 1, 0);
    for (const auto& it : items) {
        // Traverse backwards to ensure each item is used at most once
        for (int w = capacity; w >= it.weight; --w) {
            dp[w] = std::max(dp[w], dp[w - it.weight] + it.value);
        }
    }
    return dp[capacity];
}

} // namespace knapsack
