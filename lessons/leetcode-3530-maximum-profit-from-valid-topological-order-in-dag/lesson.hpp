#pragma once

#include <algorithm>
#include <bitset>
#include <vector>

namespace lab {
class Solution {
public:
    int maxProfit(int n, std::vector<std::vector<int>>& edges, std::vector<int>& score) {
        std::vector<unsigned> required(n, 0);
        for (const auto& edge : edges) {
            required[edge[1]] |= 1u << edge[0];
        }

        const unsigned limit = 1u << n;
        std::vector<int> dp(limit, -1);
        dp[0] = 0;
        for (unsigned mask = 0; mask < limit; ++mask) {
            if (dp[mask] < 0) continue;
            const int position = static_cast<int>(std::bitset<22>(mask).count()) + 1;
            for (int v = 0; v < n; ++v) {
                const unsigned bit = 1u << v;
                if ((mask & bit) || (mask & required[v]) != required[v]) continue;
                int& next = dp[mask | bit];
                next = std::max(next, dp[mask] + position * score[v]);
            }
        }
        return dp.back();
    }
};
}  // namespace lab
