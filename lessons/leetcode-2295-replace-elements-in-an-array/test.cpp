#include "lesson.hpp"

#include <cstdlib>
#include <iostream>
#include <vector>

namespace lab {
namespace {
void check(const char* name, std::vector<int> nums,
           std::vector<std::vector<int>> operations,
           const std::vector<int>& expected) {
    const auto actual = Solution{}.arrayChange(nums, operations);
    if (actual != expected || nums != expected) {
        std::cerr << "Incorrect result or updated array: " << name << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void check_maximum_sizes() {
    constexpr int count = 100000;
    constexpr int max_value = 1000000;
    std::vector<int> nums;
    std::vector<std::vector<int>> operations;
    std::vector<int> expected;
    for (int i = 1; i <= count; ++i) {
        nums.push_back(i);
        operations.push_back({count - i + 1, max_value - count + i});
        expected.push_back(max_value - i + 1);
    }
    check("maximum array and operation counts", nums, operations, expected);
}
}  // namespace

void run_tests() {
    check("minimum sizes and value bounds", {1}, {{1, 1000000}}, {1000000});
    check("reusing a freed value at another index",
          {9, 5, 12}, {{9, 18}, {12, 9}, {18, 4}, {9, 20}}, {4, 5, 20});
    check("chain returns to the initial value",
          {30, 8}, {{30, 50}, {50, 40}, {40, 30}}, {30, 8});
    check("replacements preserve indices",
          {14, 6, 11}, {{11, 3}, {14, 22}}, {22, 6, 3});
    check_maximum_sizes();
    std::cout << "LeetCode 2295: all five cases passed\n";
}
}  // namespace lab

int main() { lab::run_tests(); }
