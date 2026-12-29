#include "lesson.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

namespace lab {
namespace {
using Edges = std::vector<std::vector<int>>;

bool check(const char* name, Edges edges, std::vector<int> score, int expected) {
    const int actual = Solution{}.maxProfit(static_cast<int>(score.size()), edges, score);
    if (actual == expected) return true;
    std::cerr << name << ": expected " << expected << ", got " << actual << '\n';
    return false;
}

int byPermutation(const Edges& edges, const std::vector<int>& score) {
    std::vector<int> position(score.size());
    std::iota(position.begin(), position.end(), 1);
    int best = 0;
    do {
        bool valid = true;
        for (const auto& edge : edges) {
            if (position[edge[0]] >= position[edge[1]]) valid = false;
        }
        if (valid) {
            best = std::max(best, std::inner_product(
                score.begin(), score.end(), position.begin(), 0));
        }
    } while (std::next_permutation(position.begin(), position.end()));
    return best;
}

bool runTests() {
    if (!check("singleton", {}, {1}, 1)) return false;
    if (!check("free order", {}, {7, 2, 2, 4}, 2 + 4 + 12 + 28)) return false;
    if (!check("greedy trap", {{2, 0}}, {1, 4, 5}, 5 + 2 + 12)) return false;

    const Edges possible{{2, 0}, {2, 3}, {2, 1}, {0, 3}, {0, 1}, {3, 1}};
    const std::vector<int> score{8, 1, 6, 3};
    for (unsigned subset = 0; subset < (1u << possible.size()); ++subset) {
        Edges edges;
        for (std::size_t i = 0; i < possible.size(); ++i) {
            if (subset & (1u << i)) edges.push_back(possible[i]);
        }
        if (!check("four nodes", edges, score, byPermutation(edges, score))) {
            std::cerr << "Edge subset: " << subset << '\n';
            return false;
        }
    }

    Edges dense;
    std::vector<int> descending(22);
    for (int u = 21; u >= 0; --u) {
        descending[u] = u + 1;
        for (int v = 0; v < u; ++v) dense.push_back({u, v});
    }
    // Forced scores 22, 21, ..., 1 give sum k * (23 - k).
    if (!check("complete DAG", dense, descending, 2024)) return false;
    return check("maximum profit", {}, std::vector<int>(22, 100000), 25300000);
}
}  // namespace
}  // namespace lab

int main() {
    return lab::runTests() ? 0 : 1;
}
