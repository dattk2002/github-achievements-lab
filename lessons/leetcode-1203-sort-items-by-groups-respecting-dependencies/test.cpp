#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
// Validate the contract directly; accept every valid answer, not a fixed order.
bool valid(const std::vector<int>& order, int n, int m, const std::vector<int>& group,
           const std::vector<std::vector<int>>& before) {
    if (order.size() != static_cast<std::size_t>(n)) return false;
    std::vector<int> position(n,-1), first(m,n), last(m,-1), count(m,0);
    for (int i = 0; i < n; ++i) {
        const int item = order[i];
        if (item < 0 || item >= n || position[item] != -1) return false;
        position[item] = i;
    }
    for (int item = 0; item < n; ++item) {
        for (int predecessor : before[item]) if (position[predecessor] >= position[item]) return false;
        const int g = group[item];
        if (g >= 0) {
            first[g] = std::min(first[g],position[item]); last[g] = std::max(last[g],position[item]); ++count[g];
        }
    }
    for (int g = 0; g < m; ++g) if (count[g] && last[g]-first[g]+1 != count[g]) return false;
    return true;
}
bool oracle(int n, int m, const std::vector<int>& group, const std::vector<std::vector<int>>& before) {
    std::vector<int> order(n); std::iota(order.begin(),order.end(),0);
    do { if (valid(order,n,m,group,before)) return true; } while (std::next_permutation(order.begin(),order.end()));
    return false;
}
void check(lab::Solution& solution, int n, int m, std::vector<int> group,
           std::vector<std::vector<int>> before, bool feasible) {
    const auto original_group = group; const auto original_before = before;
    const auto answer = solution.sortItems(n,m,group,before);
    require(feasible ? valid(answer,n,m,original_group,original_before) : answer.empty(),
            "grouped order violates contract or disagrees with permutation feasibility");
    require(group == original_group && before == original_before, "group/dependency inputs changed");
}
int main() {
    lab::Solution reused;
    check(reused,6,2,{0,1,0,1,-1,-1},{{},{0},{},{2},{3},{4}},true);
    check(reused,4,2,{0,0,1,1},{{},{3},{0},{}},false); // Item DAG, group cycle.
    check(reused,3,1,{0,0,0},{{2},{0},{1}},false); // Item cycle within one group.
    check(reused,4,2,{-1,-1,0,1},{{},{2},{0},{1}},true); // Ungrouped items are separate.
    check(reused,4,4,{0,0,-1,-1},{{},{0},{1},{2}},true); // Empty original groups.
    unsigned checked = 0;
    for (int n = 1; n <= 3; ++n) {
        const int m = std::min(n,2); unsigned assignments = 1;
        for (int i = 0; i < n; ++i) assignments *= static_cast<unsigned>(m+1);
        std::vector<std::pair<int,int>> edges;
        for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v) if (u != v) edges.emplace_back(u,v);
        for (unsigned code = 0; code < assignments; ++code) {
            auto digits = code; std::vector<int> group(n);
            for (int& g : group) { g = static_cast<int>(digits%static_cast<unsigned>(m+1))-1; digits /= static_cast<unsigned>(m+1); }
            for (unsigned mask = 0; mask < (1u<<edges.size()); ++mask) {
                std::vector<std::vector<int>> before(n);
                for (std::size_t i = 0; i < edges.size(); ++i) if (mask & (1u<<i)) before[edges[i].second].push_back(edges[i].first);
                check(reused,n,m,group,before,oracle(n,m,group,before)); ++checked;
            }
        }
    }
    std::mt19937 random(1203);
    for (int trial = 0; trial < 300; ++trial) {
        const int n = 1+static_cast<int>(random()%7), m = 1+static_cast<int>(random()%n);
        std::vector<int> group(n); std::vector<std::vector<int>> before(n);
        for (int& g : group) g = static_cast<int>(random()%static_cast<unsigned>(m+1))-1;
        for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v) if (u != v && random()%6 == 0) before[v].push_back(u);
        check(reused,n,m,group,before,oracle(n,m,group,before));
    }
    const int n = 30000; std::vector<std::vector<int>> chain(n);
    for (int i = 1; i < n; ++i) chain[i].push_back(i-1);
    check(reused,n,n,std::vector<int>(n,-1),chain,true);
    check(reused,n,1,std::vector<int>(n,0),chain,true);
    std::vector<int> alternating(n); for (int i = 0; i < n; ++i) alternating[i] = i%2;
    check(reused,n,2,alternating,chain,false);
    std::cout << "LC1203: " << checked << " exhaustive feasibility cases, 300 random and boundaries passed\n";
}
