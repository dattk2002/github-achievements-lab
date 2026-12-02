#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
// Search all reachable strings by legal swaps, without DSU or component sorting.
std::string oracle(const std::string& initial, const std::vector<std::vector<int>>& pairs) {
    std::set<std::string> seen{initial}; std::queue<std::string> pending; pending.push(initial);
    while (!pending.empty()) {
        const auto current = pending.front(); pending.pop();
        for (const auto& pair : pairs) {
            auto next = current; std::swap(next[pair[0]],next[pair[1]]);
            if (seen.insert(next).second) pending.push(next);
        }
    }
    return *seen.begin();
}
void check(const std::string& initial, std::vector<std::vector<int>> pairs, const std::string& expected) {
    const auto before = pairs;
    require(lab::Solution{}.smallestStringWithSwaps(initial,pairs) == expected,
            "smallest reachable string differs from legal-swap BFS");
    require(pairs == before, "swap pairs changed");
}
int main() {
    check("zebra",{{0,2},{2,4},{1,3}},"aebrz");
    check("bca",{},"bca"); check("bca",{{0,0},{0,2},{0,2}},"acb");
    unsigned checked = 0;
    for (int n = 1; n <= 4; ++n) {
        std::vector<std::vector<int>> edges;
        for (int i = 0; i < n; ++i) for (int j = i+1; j < n; ++j) edges.push_back({i,j});
        unsigned strings = 1; for (int i = 0; i < n; ++i) strings *= 3;
        for (unsigned graph = 0; graph < (1u<<edges.size()); ++graph) {
            std::vector<std::vector<int>> pairs;
            for (std::size_t edge = 0; edge < edges.size(); ++edge) if (graph & (1u<<edge)) pairs.push_back(edges[edge]);
            for (unsigned code = 0; code < strings; ++code) {
                auto digits = code; std::string initial;
                for (int i = 0; i < n; ++i) { initial += static_cast<char>('a'+digits%3); digits /= 3; }
                check(initial,pairs,oracle(initial,pairs)); ++checked;
            }
        }
    }
    std::mt19937 random(1202);
    for (int trial = 0; trial < 200; ++trial) {
        const unsigned n = 1+random()%5; std::string initial;
        for (unsigned i = 0; i < n; ++i) initial += static_cast<char>('a'+random()%26);
        std::vector<std::vector<int>> pairs;
        for (unsigned edge = 0, count = random()%11; edge < count; ++edge)
            pairs.push_back({static_cast<int>(random()%n),static_cast<int>(random()%n)});
        check(initial,pairs,oracle(initial,pairs));
    }
    std::string large;
    std::vector<std::vector<int>> chain;
    for (int i = 0; i < 100000; ++i) {
        large += static_cast<char>('z'-i%26);
        if (i) chain.push_back({i-1,i});
    }
    chain.push_back({0,0}); auto sorted = large; std::sort(sorted.begin(),sorted.end());
    check(large,chain,sorted); check(large,{},large);
    check("m",std::vector<std::vector<int>>(100000,{0,0}),"m");
    std::cout << "LC1202: " << checked << " exhaustive graph/string cases, 200 random and boundaries passed\n";
}
