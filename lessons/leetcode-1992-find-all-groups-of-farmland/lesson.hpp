#pragma once

#include <vector>

namespace lab {
class Solution {
public:
    std::vector<std::vector<int>> findFarmland(std::vector<std::vector<int>>& land) {
        const int rows = static_cast<int>(land.size());
        const int cols = static_cast<int>(land.front().size());
        std::vector<std::vector<int>> groups;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (!land[r][c] || (r > 0 && land[r - 1][c]) || (c > 0 && land[r][c - 1])) {
                    continue;
                }

                int bottom = r;
                int right = c;
                while (bottom + 1 < rows && land[bottom + 1][c]) ++bottom;
                while (right + 1 < cols && land[r][right + 1]) ++right;
                groups.push_back({r, c, bottom, right});
            }
        }
        return groups;
    }
};
}  // namespace lab
