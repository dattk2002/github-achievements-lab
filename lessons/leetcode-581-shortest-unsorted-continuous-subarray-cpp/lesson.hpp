#pragma once
#include <algorithm>
#include <vector>

namespace lab {
class Solution {
public:
    int findUnsortedSubarray(std::vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        int maximum = nums.front(), right = -1;
        for (int i = 0; i < n; ++i) {
            if (nums[i] < maximum) right = i;
            maximum = std::max(maximum, nums[i]);
        }
        if (right == -1) return 0;
        int minimum = nums.back(), left = n;
        for (int i = n - 1; i >= 0; --i) {
            if (nums[i] > minimum) left = i;
            minimum = std::min(minimum, nums[i]);
        }
        return right - left + 1;
    }
};
} // namespace lab
