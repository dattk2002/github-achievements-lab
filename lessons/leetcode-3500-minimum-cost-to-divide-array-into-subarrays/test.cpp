#include "lesson.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

namespace lab {
namespace {
void check(std::vector<int> nums, std::vector<int> cost, int k, long long expected) {
    const auto original_nums = nums;
    const auto original_cost = cost;
    const auto actual = Solution{}.minimumCost(nums, cost, k);
    if (actual != expected || nums != original_nums || cost != original_cost) {
        std::cerr << "n=" << nums.size() << " k=" << k << " expected=" << expected
                  << " actual=" << actual << " inputs changed="
                  << (nums != original_nums || cost != original_cost) << '\n';
        std::exit(EXIT_FAILURE);
    }
}

// For n <= 9, score every cut mask using the original segment numbers.
long long brute(const std::vector<int>& nums, const std::vector<int>& cost, int k) {
    const int n = static_cast<int>(nums.size());
    long long best = std::numeric_limits<long long>::max();
    for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        long long prefix = 0, weight = 0, total = 0;
        int order = 1;
        for (int i = 0; i < n; ++i) {
            prefix += nums[i];
            weight += cost[i];
            if (i == n - 1 || (mask & (1 << i))) {
                total += (prefix + k * order) * weight;
                weight = 0;
                ++order;
            }
        }
        best = std::min(best, total);
    }
    return best;
}

void run_tests() {
    check({1}, {1}, 1, 2);
    check({1000}, {1000}, 1000, 2'000'000);
    check({2, 5, 1}, {3, 1, 4}, 2, 72);
    check({2, 5, 1}, {3, 1, 4}, 1000, 8064);
    check({1, 1}, {1, 1}, 1, 6);  // Both partitions tie.
    check({4, 4, 4}, {1, 1, 1}, 1, 30);

    std::mt19937 random(3500);
    for (int n = 1; n <= 9; ++n) {
        for (int trial = 0; trial < 100; ++trial) {
            std::vector<int> nums(n), cost(n);
            for (int& x : nums) x = 1 + random() % 1000;
            for (int& x : cost) x = 1 + random() % 1000;
            const int k = 1 + random() % 1000;
            check(nums, cost, k, brute(nums, cost, k));
        }
    }

    // Each new cut saves at least 1,000,000 and adds at most 999,000.
    const std::vector<int> large(1000, 1000);
    check(large, large, 1, 1001LL * 1000 * (1000 * 1001 / 2));
}
}  // namespace
}  // namespace lab

int main() {
    lab::run_tests();
}
