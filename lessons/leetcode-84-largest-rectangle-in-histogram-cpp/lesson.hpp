#pragma once
#include <algorithm>
#include <vector>

namespace lab {
class Solution {
public:
    int largestRectangleArea(std::vector<int>& heights) {
        const int n = static_cast<int>(heights.size());
        std::vector<int> stack;
        stack.reserve(heights.size());
        long long best = 0;
        for (int i = 0; i <= n; ++i) {
            const int current = i == n ? 0 : heights[i];
            while (!stack.empty() && heights[stack.back()] > current) {
                const int height = heights[stack.back()];
                stack.pop_back();
                const int left = stack.empty() ? 0 : stack.back() + 1;
                best = std::max(best, 1LL * height * (i - left));
            }
            if (i < n) stack.push_back(i);
        }
        return static_cast<int>(best); // n <= 1e5, height <= 1e4: area <= 1e9.
    }
};
}  // namespace lab
