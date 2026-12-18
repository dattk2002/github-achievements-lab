#pragma once

#include <algorithm>
#include <limits>
#include <vector>

namespace lab {
class Solution {
public:
    // Equal lengths in [1, 1000], all entries and k in [1, 1000].
    long long minimumCost(std::vector<int>& nums, std::vector<int>& cost, int k) {
        const int n = static_cast<int>(nums.size());
        std::vector<long long> prefix(n + 1), weight(n + 1);
        for (int i = 0; i < n; ++i) {
            prefix[i + 1] = prefix[i] + nums[i];
            weight[i + 1] = weight[i] + cost[i];
        }

        std::vector<long long> dp(n + 1, std::numeric_limits<long long>::max());
        dp[0] = 0;
        for (int end = 1; end <= n; ++end) {
            for (int start = 0; start < end; ++start) {
                // Starting a segment raises the order of the entire suffix by one.
                const long long fee = k * (weight[n] - weight[start]);
                const long long base = prefix[end] * (weight[end] - weight[start]);
                dp[end] = std::min(dp[end], dp[start] + fee + base);
            }
        }
        return dp[n];
    }
};
}  // namespace lab
