#include "lesson.hpp"

#include <iostream>
#include <vector>

namespace lab {
bool check(const char* name, std::vector<std::vector<int>> edges, int expected) {
    const int actual = Solution{}.findCenter(edges);
    if (actual == expected) {
        return true;
    }
    std::cerr << name << ": expected " << expected << ", got " << actual << '\n';
    return false;
}
}  // namespace lab

int main() {
    bool ok = lab::check("minimum star", {{3, 2}, {3, 1}}, 3);
    ok &= lab::check("left then right", {{4, 5}, {2, 4}, {4, 1}, {3, 4}}, 4);
    ok &= lab::check("right then left", {{4, 1}, {1, 3}, {2, 1}}, 1);
    ok &= lab::check("both right", {{1, 3}, {4, 3}, {3, 2}}, 3);

    constexpr int n = 100000;
    std::vector<std::vector<int>> edges;
    edges.reserve(n - 1);
    for (int leaf = 1; leaf < n; ++leaf) {
        edges.push_back({leaf, n});
    }
    ok &= lab::check("maximum star", edges, n);
    return ok ? 0 : 1;
}
