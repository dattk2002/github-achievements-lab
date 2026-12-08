#pragma once

#include <cstdlib>
#include <limits>
#include <numeric>
#include <vector>

namespace lab {

class Solution {
public:
    int minimumAverageDifference(std::vector<int>& nums) {
        const int size = static_cast<int>(nums.size());
        const long long total = std::accumulate(nums.begin(), nums.end(), 0LL);
        long long prefix_sum = 0;
        long long best_difference = std::numeric_limits<long long>::max();
        int best_index = 0;

        for (int index = 0; index < size; ++index) {
            prefix_sum += nums[index];
            const int suffix_size = size - index - 1;
            const long long prefix_average = prefix_sum / (index + 1);
            const long long suffix_average =
                suffix_size == 0 ? 0 : (total - prefix_sum) / suffix_size;
            const long long difference = std::abs(prefix_average - suffix_average);

            if (difference < best_difference) {
                best_difference = difference;
                best_index = index;
            }
        }
        return best_index;
    }
};

}  // namespace lab
