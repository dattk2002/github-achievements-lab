#pragma once
#include <algorithm>
#include <numeric>
#include <vector>

namespace lab {
class Solution {
public:
    int shipWithinDays(std::vector<int>& weights, int days) {
        int left = *std::max_element(weights.begin(),weights.end());
        int right = std::accumulate(weights.begin(),weights.end(),0);
        const auto feasible = [&](int capacity) {
            int used = 1, load = 0;
            for (int weight : weights) {
                if (load+weight > capacity) {
                    ++used;
                    load = 0;
                }
                load += weight;
                if (used > days) return false;
            }
            return true;
        };
        while (left < right) {
            const int middle = left+(right-left)/2;
            if (feasible(middle)) right = middle;
            else left = middle+1;
        }
        return left;
    }
};
}  // namespace lab
