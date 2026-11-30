#pragma once
#include <cstddef>
#include <vector>

namespace lab {
class Solution {
public:
    std::vector<int> searchRange(std::vector<int>& nums, int target) {
        const auto boundary = [&](bool upper) {
            std::size_t left = 0, right = nums.size();
            while (left < right) {
                const auto middle = left + (right - left) / 2;
                if (nums[middle] < target || (upper && nums[middle] == target))
                    left = middle + 1;
                else right = middle;
            }
            return left;
        };
        const auto first = boundary(false);
        if (first == nums.size() || nums[first] != target) return {-1,-1};
        return {static_cast<int>(first), static_cast<int>(boundary(true)) - 1};
    }
};
}  // namespace lab
