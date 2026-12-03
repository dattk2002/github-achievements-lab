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
    for (std::size_t left = 0; left < values.size(); ++left) {
        int zero = 0, one = 0;
        for (std::size_t right = left; right < values.size(); ++right) {
            if (values[right] == 0) ++zero; else ++one;
            if (zero == one) best = std::max(best,static_cast<int>(right-left+1));
        }
    }
    return best;
}
void check(std::vector<int> values, int expected) {
    const auto before = values;
    require(lab::Solution{}.findMaxLength(values) == expected, "balanced interval differs from direct zero/one counts");
    require(values == before, "binary array changed");
}
int main() {
    check({1,1,0,0,1,0,1},6); check({0},0); check({1},0); check({0,1},2);
    unsigned checked = 0;
    for (int n = 1; n <= 12; ++n) for (unsigned mask = 0; mask < (1u<<n); ++mask) {
        std::vector<int> values(n); for (int i = 0; i < n; ++i) values[i] = (mask & (1u<<i)) ? 1 : 0;
        check(values,oracle(values)); ++checked;
    }
    check(std::vector<int>(100000,0),0); check(std::vector<int>(100000,1),0);
    std::vector<int> alternating(100000), blocks(100000);
    for (int i = 0; i < 100000; ++i) { alternating[i] = i%2; blocks[i] = i < 50000 ? 0 : 1; }
    check(alternating,100000); check(blocks,100000); alternating.pop_back(); check(alternating,99998);
    std::cout << "LC525: " << checked << " exhaustive arrays and prefix-balance boundaries passed\n";
}
