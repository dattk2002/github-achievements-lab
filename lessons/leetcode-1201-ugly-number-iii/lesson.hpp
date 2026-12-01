#pragma once
#include <numeric>

namespace lab {
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        const long long ab = std::lcm(1LL*a,1LL*b);
        const long long ac = std::lcm(1LL*a,1LL*c);
        const long long bc = std::lcm(1LL*b,1LL*c);
        const long long abc = std::lcm(ab,1LL*c);
        const auto count = [&](long long x) {
            return x/a + x/b + x/c - x/ab - x/ac - x/bc + x/abc;
        };
        long long left = 1, right = 2000000000;
        while (left < right) {
            const auto middle = left + (right-left)/2;
            if (count(middle) >= n) right = middle;
            else left = middle+1;
        }
        return static_cast<int>(left);
    }
};
}  // namespace lab
