#include "lesson.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace lab {
void check(std::vector<int> lights, int expected) {
    const int actual = Solution{}.minLights(lights);
    if (actual != expected) {
        std::cerr << "n=" << lights.size() << ", expected " << expected
                  << ", got " << actual << ", input prefix:";
        for (std::size_t i = 0; i < lights.size() && i < 20; ++i) {
            std::cerr << ' ' << lights[i];
        }
        std::cerr << '\n';
        std::exit(EXIT_FAILURE);
    }
}

int bruteForce(const std::vector<int>& lights) {
    const int n = static_cast<int>(lights.size());
    int best = n;
    for (int mask = 0; mask < (1 << n); ++mask) {
        std::vector<bool> visible(n);
        int added = 0;
        for (int j = 0; j < n; ++j) {
            const int installed = (mask >> j) & 1;
            added += installed;
            const int radius = std::max(lights[j], installed);
            if (radius == 0) continue;
            for (int i = 0; i < n; ++i) {
                if (std::abs(i - j) <= radius) visible[i] = true;
            }
        }
        if (std::find(visible.begin(), visible.end(), false) == visible.end()) {
            best = std::min(best, added);
        }
    }
    return best;
}

void runTests() {
    check({0}, 1);
    check({1}, 0);
    check({0, 0}, 1);
    check({0, 0, 0}, 1);
    check({0, 0, 0, 1, 0, 0, 0}, 2);
    check({0, 0, 0, 0, 0, 1, 0}, 2);
    check({2, 0, 0, 0, 0, 2}, 0);
    check({0, 0, 0, 0, 5}, 0);
    check({0, 2, 1, 0, 1, 0, 0}, 1);

    for (int n = 1; n <= 5; ++n) {
        int cases = 1;
        for (int i = 0; i < n; ++i) cases *= n + 1;
        for (int code = 0; code < cases; ++code) {
            std::vector<int> lights(n);
            int digits = code;
            for (int& radius : lights) {
                radius = digits % (n + 1);
                digits /= n + 1;
            }
            check(lights, bruteForce(lights));
        }
    }
    check(std::vector<int>(100000, 0), 33334);
    check(std::vector<int>(100000, 100000), 0);
}
}  // namespace lab

int main() {
    lab::runTests();
}
