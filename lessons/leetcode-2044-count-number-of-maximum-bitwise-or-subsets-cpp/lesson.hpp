#pragma once
#include <cstddef>
#include <vector>

namespace lab {
class Solution {
public:
    int countMaxOrSubsets(std::vector<int>& nums) {
        const auto n = nums.size();
        std::vector<int> suffix(n+1,0);
        for (std::size_t i = n; i > 0; --i) suffix[i-1] = suffix[i] | nums[i-1];
        const int target = suffix[0];
        const auto visit = [&](auto&& self, std::size_t index, int current) -> int {
            if (current == target) return static_cast<int>(1u<<(n-index));
            if (index == n || (current | suffix[index]) != target) return 0;
            return self(self,index+1,current | nums[index]) + self(self,index+1,current);
        };
        return visit(visit,0,0);
    }
};
}  // namespace lab
