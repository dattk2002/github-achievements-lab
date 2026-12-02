#pragma once
#include <algorithm>
#include <cstddef>
#include <vector>

namespace lab {
class Solution {
public:
    void rotate(std::vector<int>& nums, int k) {
        const auto shift = static_cast<std::size_t>(k)%nums.size();
        if (shift == 0) return;
        std::reverse(nums.begin(),nums.end());
        std::reverse(nums.begin(),nums.begin()+shift);
        std::reverse(nums.begin()+shift,nums.end());
    }
};
}  // namespace lab
