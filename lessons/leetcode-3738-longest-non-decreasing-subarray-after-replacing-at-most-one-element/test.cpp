#include "lesson.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace lab {
namespace {

void check(std::vector<int> nums, int expected) {
    const int actual = Solution{}.longestSubarray(nums);
    if (actual == expected) return;

    std::cerr << "Expected " << expected << ", got " << actual
              << " for n=" << nums.size();
    if (nums.size() <= 10) {
        for (int value : nums) std::cerr << ' ' << value;
    }
    std::cerr << '\n';
    std::exit(EXIT_FAILURE);
}

int bruteForce(std::vector<int> nums) {
    int best = 1;
    for (int& value : nums) {
        const int original = value;
        for (int replacement = -1; replacement <= 1; ++replacement) {
            value = replacement;
            int length = 1;
            for (std::size_t i = 1; i < nums.size(); ++i) {
                length = nums[i - 1] <= nums[i] ? length + 1 : 1;
                best = std::max(best, length);
            }
        }
        value = original;
    }
    return best;
}

void enumerate(std::vector<int>& nums, std::size_t index) {
    if (index == nums.size()) {
        check(nums, bruteForce(nums));
        return;
    }
    for (int value = -1; value <= 1; ++value) {
        nums[index] = value;
        enumerate(nums, index + 1);
    }
}

}  // namespace

void runTests() {
    check({-7}, 1);
    check({1000000000, -1000000000}, 2);
    check({-5, -5, 0, 8}, 4);
    check({9, 1, 2, 3}, 4);
    check({1, 2, 3, -9}, 4);
    check({-4, 2, 9, 2, 6}, 5);
    check({0, 3, -8, 5, 7}, 5);
    check({4, 5, 1, 2}, 3);
    check({8, 7, 6, 5, 4}, 2);
    check({9, 0, 1, 8, 2, 3, -1}, 5);

    for (int n = 1; n <= 8; ++n) {
        std::vector<int> nums(n);
        enumerate(nums, 0);
    }
    std::vector<int> large(100000, -1000000000);
    large[50000] = 1000000000;
    check(large, 100000);
}

}  // namespace lab

int main() {
    lab::runTests();
}
