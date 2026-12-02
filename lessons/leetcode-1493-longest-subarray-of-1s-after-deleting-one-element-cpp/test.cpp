#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
int oracle(const std::vector<int>& values) {
    int best = 0;
    for (std::size_t removed = 0; removed < values.size(); ++removed) {
        int run = 0;
        for (std::size_t i = 0; i < values.size(); ++i) {
            if (i == removed) continue;
            run = values[i] == 1 ? run+1 : 0; best = std::max(best,run);
        }
    }
    return best;
}
void check(std::vector<int> values, int expected) {
    const auto before = values;
    require(lab::Solution{}.longestSubarray(values) == expected,
            "longest ones differs from exact single-deletion simulation");
    require(values == before, "binary input changed");
}
int main() {
    check({1,1,0,1,1,1,0,1},5); check({1},0); check({0},0); check({1,0,0,1,1},2);
    unsigned checked = 0;
    for (int n = 1; n <= 12; ++n) {
        for (unsigned mask = 0; mask < (1u<<n); ++mask) {
            std::vector<int> values(n);
            for (int i = 0; i < n; ++i) values[i] = (mask & (1u<<i)) ? 1 : 0;
            check(values,oracle(values)); ++checked;
        }
    }
    check(std::vector<int>(100000,1),99999); check(std::vector<int>(100000,0),0);
    std::vector<int> alternating(100000);
    for (int i = 0; i < 100000; ++i) alternating[i] = i%2;
    check(alternating,2);
    std::vector<int> boundary(100000,1); boundary[0] = 0; check(boundary,99999);
    boundary[0] = 1; boundary.back() = 0; check(boundary,99999);
    std::cout << "LC1493: " << checked << " exhaustive arrays and exact-deletion boundaries passed\n";
}
