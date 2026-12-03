#pragma once
#include <algorithm>
#include <vector>

namespace lab {
class Solution {
public:
    int findMaxLength(std::vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        std::vector<int> earliest(2 * n + 1, -2);
        earliest[n] = -1;
        int balance = 0, best = 0;
        for (int i = 0; i < n; ++i) {
            balance += nums[i] == 1 ? 1 : -1;
            int& first = earliest[balance + n];
            if (first == -2) first = i;
            else best = std::max(best, i - first);
        }
        return best;
    }
};
} // namespace lab
