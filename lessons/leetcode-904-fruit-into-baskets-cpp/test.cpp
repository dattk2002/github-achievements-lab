#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
int oracle(const std::vector<int>& fruits) {
    int best = 0;
    for (std::size_t left = 0; left < fruits.size(); ++left) {
        std::set<int> types;
        for (std::size_t right = left; right < fruits.size(); ++right) {
            types.insert(fruits[right]);
            if (types.size() <= 2) best = std::max(best,static_cast<int>(right-left+1));
        }
    }
    return best;
}
void check(std::vector<int> fruits, int expected) {
    const auto before = fruits;
    require(lab::Solution{}.totalFruit(fruits) == expected, "two-type window differs from interval oracle");
    require(fruits == before, "fruits changed");
}
int main() {
    check({0,1,1,2,1,2,3},5); check({0},1); check({1,1},2);
    unsigned checked = 0;
    for (int n = 1; n <= 9; ++n) {
        const unsigned base = static_cast<unsigned>(std::min(n,3)); unsigned configurations = 1;
        for (int i = 0; i < n; ++i) configurations *= base;
        for (unsigned code = 0; code < configurations; ++code) {
            auto digits = code; std::vector<int> fruits(n);
            for (int& fruit : fruits) { fruit = static_cast<int>(digits%base); digits /= base; }
            check(fruits,oracle(fruits)); ++checked;
        }
    }
    std::mt19937 random(904);
    for (int trial = 0; trial < 1000; ++trial) {
        const unsigned n = 1+random()%200; std::vector<int> fruits(n);
        for (int& fruit : fruits) fruit = static_cast<int>(random()%n);
        check(fruits,oracle(fruits));
    }
    check(std::vector<int>(100000,0),100000);
    std::vector<int> alternating(100000), cyclic(100000), blocks(100000), unique(100000);
    for (int i = 0; i < 100000; ++i) {
        alternating[i] = i%2 == 0 ? 0 : 99999; cyclic[i] = i%3;
        blocks[i] = i < 40000 ? 0 : (i < 70000 ? 1 : 2);
    }
    std::iota(unique.begin(),unique.end(),0);
    check(alternating,100000); check(cyclic,2); check(blocks,70000); check(unique,2);
    std::cout << "LC904: " << checked << " exhaustive arrays, 1000 random and boundary cases passed\n";
}
