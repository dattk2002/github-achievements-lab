#pragma once
#include <algorithm>
#include <vector>

namespace lab {
class Solution {
public:
    int longestSubarray(std::vector<int>& nums) {
        int left = 0, zeros = 0, best = 0;
        for (int right = 0; right < static_cast<int>(nums.size()); ++right) {
            if (nums[right] == 0) ++zeros;
            while (zeros > 1) {
                if (nums[left] == 0) --zeros;
                ++left;
            }
            best = std::max(best,right-left); // Exactly one element must be deleted.
        }
        return best;
    }
};
}  // namespace lab
