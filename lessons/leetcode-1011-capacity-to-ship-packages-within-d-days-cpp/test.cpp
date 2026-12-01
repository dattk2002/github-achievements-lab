#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
// Enumerate every partition cut mask, without greedy loading or capacity search.
std::vector<int> oracle(const std::vector<int>& weights) {
    const int n = static_cast<int>(weights.size());
    std::vector<int> best(n+1,std::numeric_limits<int>::max());
    for (unsigned cuts = 0; cuts < (1u<<(n-1)); ++cuts) {
        int groups = 1, current = 0, worst = 0;
        for (int i = 0; i < n; ++i) {
            current += weights[i];
            if (i == n-1 || (cuts & (1u<<i))) {
                worst = std::max(worst,current); current = 0;
                if (i != n-1) ++groups;
            }
        }
        best[groups] = std::min(best[groups],worst);
    }
    for (int days = 2; days <= n; ++days) best[days] = std::min(best[days],best[days-1]);
    return best;
}
void check(std::vector<int> weights, int days, int expected) {
    const auto before = weights;
    require(lab::Solution{}.shipWithinDays(weights,days) == expected, "capacity differs from cut-mask oracle");
    require(weights == before, "package order or weights changed");
}
int main() {
    check({4,1,7,3,2},2,12); check({1,1,8,1,1},2,10); check({500},1,500);
    unsigned configurations = 4, checked = 0;
    for (int n = 1; n <= 7; ++n) {
        for (unsigned code = 0; code < configurations; ++code) {
            auto digits = code; std::vector<int> weights(n);
            for (int& weight : weights) { weight = 1+static_cast<int>(digits%4); digits /= 4; }
            const auto best = oracle(weights);
            for (int days = 1; days <= n; ++days) { check(weights,days,best[days]); ++checked; }
        }
        configurations *= 4;
    }
    check(std::vector<int>(50000,500),1,25000000);
    check(std::vector<int>(50000,500),50000,500);
    check(std::vector<int>(50000,500),123,203500);
    check({2,2,2,2},2,4); // Equality fits; no unnecessary new day.
    std::cout << "LC1011: " << checked << " exhaustive weight/day pairs and boundaries passed\n";
}
