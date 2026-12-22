#pragma once

#include <algorithm>
#include <array>
#include <numeric>
#include <string>

namespace lab {

class Solution {
public:
    int minDeletion(std::string s, int k) {
        std::array<int, 26> counts{};
        for (char c : s) ++counts[c - 'a'];

        std::sort(counts.begin(), counts.end());
        // Keep the k largest groups. Absent letters cost nothing to remove.
        return std::accumulate(counts.begin(), counts.end() - k, 0);
    }
};

}  // namespace lab
