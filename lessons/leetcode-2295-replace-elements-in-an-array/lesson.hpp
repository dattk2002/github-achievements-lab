#pragma once

#include <cstddef>
#include <unordered_map>
#include <vector>

namespace lab {
class Solution {
public:
    std::vector<int> arrayChange(std::vector<int>& nums,
                                 std::vector<std::vector<int>>& operations) {
        std::unordered_map<int, std::size_t> index_by_value;
        index_by_value.reserve(nums.size());
        for (std::size_t index = 0; index < nums.size(); ++index) {
            index_by_value.emplace(nums[index], index);
        }

        for (const auto& operation : operations) {
            const int old_value = operation[0];
            const int new_value = operation[1];
            const auto old_entry = index_by_value.find(old_value);
            const std::size_t index = old_entry->second;
            index_by_value.erase(old_entry);
            index_by_value.emplace(new_value, index);
            nums[index] = new_value;
        }
        return nums;
    }
};
}  // namespace lab
