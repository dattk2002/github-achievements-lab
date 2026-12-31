#pragma once

#include <vector>

namespace lab {
class Solution {
public:
    int findCenter(std::vector<std::vector<int>>& edges) {
        const int candidate = edges[0][0];
        if (candidate == edges[1][0] || candidate == edges[1][1]) {
            return candidate;
        }
        return edges[0][1];
    }
};
}  // namespace lab
