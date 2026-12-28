#pragma once

#include <algorithm>
#include <vector>

namespace lab {
class Solution {
public:
    int minLights(std::vector<int>& lights) {
        const int n = static_cast<int>(lights.size());
        std::vector<int> delta(n + 1);
        for (int i = 0; i < n; ++i) {
            const int radius = lights[i];
            if (radius == 0) continue;
            ++delta[std::max(0, i - radius)];
            --delta[std::min(n, i + radius + 1)];
        }

        int active = 0;
        int added = 0;
        int coveredUntil = -1;
        for (int i = 0; i < n; ++i) {
            active += delta[i];
            if (active == 0 && i > coveredUntil) {
                ++added;
                const int center = std::min(i + 1, n - 1);
                coveredUntil = std::min(center + 1, n - 1);
            }
        }
        return added;
    }
};
}  // namespace lab
