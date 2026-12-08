#include "lesson.hpp"

#include <cstdlib>
#include <iostream>
#include <vector>

namespace lab {
namespace {

void check(const char* name, std::vector<int> nums, int expected) {
    const int actual = Solution{}.minimumAverageDifference(nums);
    if (actual != expected) {
        std::cerr << name << ": expected " << expected << ", got " << actual << '\n';
        std::exit(EXIT_FAILURE);
    }
}

}  // namespace

void run_tests() {
    // Differences are 6, 1, 4, so the middle split wins.
    check("interior minimum", {1, 8, 5}, 1);
    check("single maximum value", {100000}, 0);
    check("all zero differences", {0, 0, 0}, 0);
    // Truncating each average creates a tie before the exactly equal split.
    check("round each average before comparing", {1, 2, 1, 2}, 0);
    // Differences are 1, 0, 0, 3, so the earliest minimum is at index 1.
    check("earliest index in a nonzero position", {2, 4, 3, 3}, 1);
    // The full prefix rounds to zero, matching the empty suffix.
    check("empty suffix wins", {0, 1}, 1);

    // Index 0 differs by one, and index 1 is the first equal pair after rounding.
    std::vector<int> largest(100000, 99999);
    largest.front() = 100000;
    check("maximum length and sum above 32-bit range", largest, 1);
}

}  // namespace lab

int main() {
    lab::run_tests();
}
