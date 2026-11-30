#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
int oracle(const std::vector<int>& heights) {
    int best = 0;
    for (std::size_t left = 0; left < heights.size(); ++left) {
        int minimum = heights[left];
        for (std::size_t right = left; right < heights.size(); ++right) {
            minimum = std::min(minimum,heights[right]);
            best = std::max(best,minimum*static_cast<int>(right-left+1));
        }
    }
    return best;
}
void check(std::vector<int> heights, int expected) {
    const auto before = heights;
    require(lab::Solution{}.largestRectangleArea(heights) == expected, "rectangle area differs from interval oracle");
    require(heights == before, "histogram changed");
}
int main() {
    check({2,4,4,1,3},8); check({0},0); check({9},9);
    check({4,4,1,4,4},8); check({3,1,3,3},6);
    unsigned checked = 0, configurations = 5;
    for (int n = 1; n <= 7; ++n) {
        for (unsigned code = 0; code < configurations; ++code) {
            auto digits = code; std::vector<int> heights(n);
            for (int& height : heights) { height = static_cast<int>(digits%5); digits /= 5; }
            check(heights,oracle(heights)); ++checked;
        }
        configurations *= 5;
    }
    std::mt19937 random(84);
    for (int trial = 0; trial < 500; ++trial) {
        std::vector<int> heights(1+random()%100);
        for (int& height : heights) height = static_cast<int>(random()%10001);
        check(heights,oracle(heights));
    }
    check(std::vector<int>(100000,10000),1000000000);
    check(std::vector<int>(100000,0),0);
    std::vector<int> valley(100000,10000); valley[50000] = 0; check(valley,500000000);
    std::vector<int> increasing(10000); std::iota(increasing.begin(),increasing.end(),1);
    check(increasing,25005000); std::reverse(increasing.begin(),increasing.end()); check(increasing,25005000);
    std::cout << "LC84: " << checked << " exhaustive histograms, 500 random and boundaries passed\n";
}
