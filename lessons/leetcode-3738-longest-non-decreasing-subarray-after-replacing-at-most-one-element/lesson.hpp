#pragma once

#include <algorithm>
#include <vector>

namespace lab {

class Solution {
public:
    int longestSubarray(std::vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        std::vector<int> suffix(n, 1);
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) suffix[i] = 1 + suffix[i + 1];
        }

        int best = suffix[0];
        int left = 0;
        for (int i = 0; i < n; ++i) {
            // left and right exclude the candidate replacement at i.
            const int right = i + 1 < n ? suffix[i + 1] : 0;
            best = std::max(best, 1 + std::max(left, right));
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                best = std::max(best, left + 1 + right);
            }
            left = i > 0 && nums[i - 1] <= nums[i] ? left + 1 : 1;
        }
        return best;
    }
};

}  // namespace lab
