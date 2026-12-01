#pragma once
#include <vector>

namespace lab {
class Solution {
public:
    int canCompleteCircuit(std::vector<int>& gas, std::vector<int>& cost) {
        long long total = 0, tank = 0;
        int start = 0;
        for (int i = 0; i < static_cast<int>(gas.size()); ++i) {
            const long long delta = 1LL*gas[i] - cost[i];
            total += delta;
            tank += delta;
            if (tank < 0) {
                start = i+1;
                tank = 0;
            }
        }
        return total < 0 ? -1 : start;
    }
};
}  // namespace lab
